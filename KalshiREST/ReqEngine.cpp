#include "ReqEngine.h"
#include <iostream>

void ReqEngine::startUp(std::string api_key_id,
                      std::string pem_private_key_path,
                      std::string base_url){
    api_key_id_ = api_key_id;
    base_url_ = base_url;
    load_ed25519_key(pem_private_key_path);
    init_curl();
    mShmemManager = ShmemManager::getInstance();

    mShmemManager->startUp();
}

void ReqEngine::shutDown(){
    mShmemManager->shutDown();

    delete mShmemManager;
}

void ReqEngine::run(){
    while(true){
        for(int i = 0; i < TRADE_WTHREADS; i++){
            if(mShmemManager->gotReq(i)){
                processReq(i);
            }
        }
    }
}

void ReqEngine::load_ed25519_key(const std::string& path) {
    FILE* fp = std::fopen(path.c_str(), "rb");
    if (!fp) {
        throw std::runtime_error("Failed to open Ed25519 private key file");
    }
    pkey_ = PEM_read_PrivateKey(fp, nullptr, nullptr, nullptr);
    std::fclose(fp);

    if (!pkey_ || EVP_PKEY_base_id(pkey_) != EVP_PKEY_ED25519) {
        if (pkey_) EVP_PKEY_free(pkey_);
        pkey_ = nullptr;
        throw std::runtime_error("Loaded key is not a valid Ed25519 private key");
    }
}

void ReqEngine::init_curl() {
    curl_ = curl_easy_init();
    if (!curl_) {
        throw std::runtime_error("curl_easy_init failed");
    }

    curl_easy_setopt(curl_, CURLOPT_POST, 1L);
    curl_easy_setopt(curl_, CURLOPT_TCP_KEEPALIVE, 1L);
    curl_easy_setopt(curl_, CURLOPT_TCP_KEEPIDLE, 30L);
    curl_easy_setopt(curl_, CURLOPT_TCP_KEEPINTVL, 15L);
    curl_easy_setopt(curl_, CURLOPT_TIMEOUT_MS, 2000L);
    curl_easy_setopt(curl_, CURLOPT_CONNECTTIMEOUT_MS, 1000L);
    curl_easy_setopt(curl_, CURLOPT_WRITEFUNCTION, &ReqEngine::write_cb);
    curl_easy_setopt(curl_, CURLOPT_WRITEDATA, &response_buf_);
}

std::string ReqEngine::sign_ed25519_base64(std::string_view msg) const {
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    if (!ctx) {
        throw std::runtime_error("EVP_MD_CTX_new failed");
    }

    size_t sig_len = 0;
    // Ed25519 uses one-shot signing (md == nullptr)
    if (EVP_DigestSignInit(ctx, nullptr, nullptr, nullptr, pkey_) <= 0 ||
        EVP_DigestSign(ctx, nullptr, &sig_len,
                        reinterpret_cast<const unsigned char*>(msg.data()), msg.size()) <= 0) {
        EVP_MD_CTX_free(ctx);
        throw std::runtime_error("EVP_DigestSign size query failed");
    }

    std::string raw_sig(sig_len, '\0');
    if (EVP_DigestSign(ctx, reinterpret_cast<unsigned char*>(raw_sig.data()), &sig_len,
                        reinterpret_cast<const unsigned char*>(msg.data()), msg.size()) <= 0) {
        EVP_MD_CTX_free(ctx);
        throw std::runtime_error("EVP_DigestSign failed");
    }
    EVP_MD_CTX_free(ctx);
    raw_sig.resize(sig_len);

    return base64_encode(raw_sig);
}

std::string ReqEngine::base64_encode(std::string_view data) {
    BIO* b64 = BIO_new(BIO_f_base64());
    BIO_set_flags(b64, BIO_FLAGS_BASE64_NO_NL);
    BIO* mem = BIO_new(BIO_s_mem());
    BIO_push(b64, mem);

    BIO_write(b64, data.data(), static_cast<int>(data.size()));
    BIO_flush(b64);

    BUF_MEM* bptr = nullptr;
    BIO_get_mem_ptr(mem, &bptr);
    std::string encoded(bptr->data, bptr->length);

    BIO_free_all(b64);
    return encoded;
}

size_t ReqEngine::write_cb(char* ptr, size_t size, size_t nmemb, void* userdata) {
    const size_t total = size * nmemb;
    auto* buf = static_cast<std::string*>(userdata);
    buf->append(ptr, total);
    return total;
}

HttpResponse ReqEngine::post_create_order(std::string_view json_body) {
    constexpr std::string_view kPath = "/trade-api/v2/portfolio/events/orders";
    const std::string url = base_url_ + std::string(kPath);

    const auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch())
        .count();
    const std::string ts_str = std::to_string(now_ms);

    // Sign: timestamp_ms + "POST" + path (no query string)
    std::string payload_to_sign;
    payload_to_sign.reserve(ts_str.size() + 4 + kPath.size());
    payload_to_sign.append(ts_str);
    payload_to_sign.append("POST");
    payload_to_sign.append(kPath);

    const std::string sig_b64 = sign_ed25519_base64(payload_to_sign);

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, ("KALSHI-ACCESS-KEY: " + api_key_id_).c_str());
    headers = curl_slist_append(headers, ("KALSHI-ACCESS-TIMESTAMP: " + ts_str).c_str());
    headers = curl_slist_append(headers, ("KALSHI-ACCESS-SIGNATURE: " + sig_b64).c_str());

    response_buf_.clear();
    curl_easy_setopt(curl_, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl_, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl_, CURLOPT_POSTFIELDS, json_body.data());
    curl_easy_setopt(curl_, CURLOPT_POSTFIELDSIZE, static_cast<long>(json_body.size()));

    const CURLcode res = curl_easy_perform(curl_);
    curl_slist_free_all(headers);

    if (res != CURLE_OK) {
        throw std::runtime_error(std::string("curl_easy_perform failed: ") + curl_easy_strerror(res));
    }

    HttpResponse out;
    curl_easy_getinfo(curl_, CURLINFO_RESPONSE_CODE, &out.status_code);
    out.body = std::move(response_buf_);
    return out;
}

void ReqEngine::processReq(const int& index){
    mShmemManager->getReq(currentReq, index);

    if(currentReq.m_type == req_type::NEWORDER){
        double price = double(currentReq.m_req_price) / 10000.0;
        double contracts = double(currentReq.m_order_quant) / 100.0;
        std::string order_id = std::to_string(currentReq.m_order_id);
        std::string order_side;

        if(currentReq.m_order_side == side::BUY){
            order_side = "bid";
        }
        else if(currentReq.m_order_side == side::SELL){
            order_side = "ask";
        }

        const std::string body = R"({
            "ticker": "KXINX-26NOV27-B5900",
            "side": "bid",
            "count": "10.00",
            "price": "0.4500",
            "time_in_force": "good_till_canceled",
            "self_trade_prevention_type": "taker_at_cross",
            "client_order_id": "10042"
        })";

        // First call opens TCP + TLS; subsequent calls on this sender reuse the connection
        auto resp1 = post_create_order(body);
    }
    else if(currentReq.m_type == req_type::MODORDER){
        const std::string body = R"({
            "ticker": "KXINX-26NOV27-B5900",
            "side": "bid",
            "count": "10.00",
            "price": "0.4500",
            "time_in_force": "good_till_canceled",
            "self_trade_prevention_type": "taker_at_cross",
            "client_order_id": "10042"
        })";

        // First call opens TCP + TLS; subsequent calls on this sender reuse the connection
        auto resp1 = post_create_order(body);
    }
    else if(currentReq.m_type == req_type::CANCEL){
        const std::string body = R"({
            "ticker": "KXINX-26NOV27-B5900",
            "side": "bid",
            "count": "10.00",
            "price": "0.4500",
            "time_in_force": "good_till_canceled",
            "self_trade_prevention_type": "taker_at_cross",
            "client_order_id": "10042"
        })";

        // First call opens TCP + TLS; subsequent calls on this sender reuse the connection
        auto resp1 = post_create_order(body);
    }
}
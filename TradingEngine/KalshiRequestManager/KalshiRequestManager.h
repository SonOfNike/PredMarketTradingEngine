#pragma once

#include "../Utils/Request.h"
#include "../Utils/OrderResponse.h"
#include "../Utils/ErrorQueue.h"
#include "../Utils/RequestQueue.h"
#include "../../../Utils/simdjson/simdjson.h"
#include <vector>

#include <chrono>
#include <cstdint>
#include <curl/curl.h>
#include <openssl/bio.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <stdexcept>
#include <string>
#include <string_view>
#include "../SymbolIDManager/SymbolIDManager.h"

struct HttpResponse {
    long status_code = 0;
    std::string body;
};

class KalshiRequestManager {
    // singletons
    SymbolIDManager* mSymIDManager = nullptr;

    Request    currentReq;
    OrderResponse   newError;

    int32_t next_req_read_index = 0;

    ErrorQueue* errors = nullptr;
    RequestQueue* requests = nullptr;

    std::string api_key_id_;
    std::string base_url_;
    EVP_PKEY* pkey_ = nullptr;
    CURL* curl_ = nullptr;
    std::string response_buf_;

    void load_ed25519_key(const std::string& path);

    void init_curl();

    std::string sign_ed25519_base64(std::string_view msg) const;

    static std::string base64_encode(std::string_view data);

    static size_t write_cb(char* ptr, size_t size, size_t nmemb, void* userdata);

    simdjson::ondemand::parser parser;

    std::unordered_map<int64_t, std::string> client_id_to_order_id;

    static KalshiRequestManager* uniqueInstance;
    KalshiRequestManager(){;}

public:
    static KalshiRequestManager* getInstance();

    HttpResponse post_create_order(std::string_view json_body);
    HttpResponse cancel_order(std::string_view order_id, std::string_view market_ticker = {});

    void startUp(std::string api_key_id,
                      std::string pem_private_key_path,
                      std::string base_url = "https://external-api.kalshi.com");
    void shutDown();
    void run();
    void processReq();
    bool gotReq();
    void getReq();
    void write_error();
};
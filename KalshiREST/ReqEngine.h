#pragma once

#include "ShmemManager.h"
#include "../PredMarketUtils/OrderRequest.h"
#include "../PredMarketUtils/OrderResponse.h"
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

struct HttpResponse {
    long status_code = 0;
    std::string body;
};

class ReqEngine {
    // singletons
    ShmemManager* mShmemManager;

    OrderRequest    currentReq;
    OrderResponse   newError;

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

public:

    ReqEngine(){;}
    ~ReqEngine(){
        if (curl_) {
            curl_easy_cleanup(curl_);
        }
        if (pkey_) {
            EVP_PKEY_free(pkey_);
        }
    }

    HttpResponse post_create_order(std::string_view json_body);

    void startUp(std::string api_key_id,
                      std::string pem_private_key_path,
                      std::string base_url = "https://external-api.kalshi.com");
    void shutDown();
    void run();
    void processReq(const int& index);
};
#pragma once

#include <iostream>
#include <string>
#include <chrono>
#include <vector>
#include <openssl/pem.h>
#include <openssl/evp.h>
#include <openssl/rsa.h>
#include <openssl/bio.h>
#include <websocketpp/config/asio_client.hpp>
#include <websocketpp/client.hpp>
#include "../Utils/KalshiMDQueue.h"
#include "../SymbolIDManager/SymbolIDManager.h"

using client = websocketpp::client<websocketpp::config::asio_tls_client>;
using websocketpp::connection_hdl;

// ============================================================================
// OpenSSL RSA-PSS Signer for Kalshi Authentication
// ============================================================================
class KalshiSigner {
public:
    static std::string sign_rsa_pss(const std::string& pem_path, const std::string& payload);

private:
    static std::string base64_encode(const unsigned char* input, size_t length);
};

// ============================================================================
// Kalshi WebSocket Client
// ============================================================================
class KalshiMDManager {
private:
    client ws_client_;
    connection_hdl hdl_;
    std::string access_key_;
    std::string pem_key_path_;

    KalshiMDQueue* md_queue = nullptr;
    SymbolIDManager* mSymIDManager = nullptr;

    static KalshiMDManager* uniqueInstance;
    KalshiMDManager(){;}

public:
    static KalshiMDManager* getInstance();

    void startUp(std::string access_key, std::string pem_key_path);
    void shutDown();

    void connect(const std::string& uri);
    void on_open(connection_hdl hdl);
    void on_message(connection_hdl, client::message_ptr msg);
    void on_fail(connection_hdl hdl);
};
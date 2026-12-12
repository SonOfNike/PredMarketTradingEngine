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
#include "ResponseProcessor.h"

#include "KalshiSigner.h"

using client = websocketpp::client<websocketpp::config::asio_tls_client>;
using websocketpp::connection_hdl;

// ============================================================================
// OpenSSL RSA-PSS Signer for Kalshi Authentication
// ============================================================================

// ============================================================================
// Kalshi WebSocket Client
// ============================================================================
class KalshiResponseManager {
private:
    client ws_client_;
    connection_hdl hdl_;
    std::string access_key_;
    std::string pem_key_path_;

    ResponseProcessor*  mResponseProcessor;

    static KalshiResponseManager* uniqueInstance;
    KalshiResponseManager(){;}

public:
    static KalshiResponseManager* getInstance();

    void startUp(std::string access_key, std::string pem_key_path);
    void shutDown();

    void connect(const std::string& uri);
    void on_open(connection_hdl hdl);
    void on_message(connection_hdl, client::message_ptr msg);
    void on_fail(connection_hdl hdl);
};
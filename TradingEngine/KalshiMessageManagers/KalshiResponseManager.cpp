#include "KalshiResponseManager.h"

KalshiResponseManager* KalshiResponseManager::uniqueInstance = nullptr;

KalshiResponseManager* KalshiResponseManager::getInstance(){
    if(uniqueInstance == nullptr){
        uniqueInstance = new KalshiResponseManager();
    }
    return uniqueInstance;
}

void KalshiResponseManager::connect(const std::string& uri) {
    websocketpp::lib::error_code ec;
    client::connection_ptr conn = ws_client_.get_connection(uri, ec);
    if (ec) {
        std::cerr << "Initialization error: " << ec.message() << std::endl;
        return;
    }

    // --- Kalshi RSA-PSS Handshake Signing ---
    // Payload string: timestamp_ms + "GET" + "/trade-api/ws/v2"
    auto now = std::chrono::system_clock::now();
    auto ts_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                        now.time_since_epoch()).count();
    std::string ts_str = std::to_string(ts_ms);

    std::string path = "/trade-api/ws/v2";
    std::string sign_payload = ts_str + "GET" + path;
    std::string signature = KalshiSigner::sign_rsa_pss(pem_key_path_, sign_payload);

    // Append required Kalshi HTTP headers to the upgrade request
    conn->append_header("KALSHI-ACCESS-KEY", access_key_);
    conn->append_header("KALSHI-ACCESS-SIGNATURE", signature);
    conn->append_header("KALSHI-ACCESS-TIMESTAMP", ts_str);

    ws_client_.connect(conn);
    ws_client_.run();
}

void KalshiResponseManager::on_open(connection_hdl hdl) {
    hdl_ = hdl;
    std::cout << "[WS] Connected and authenticated successfully!\n";

    // Subscribe to a market orderbook feed
    std::string subscribe_msg = R"({
        "id": 2,
        "cmd": "subscribe",
        "params": {
            "channels": ["user_orders", "fill"]
        }
    })";

    websocketpp::lib::error_code ec;
    ws_client_.send(hdl_, subscribe_msg, websocketpp::frame::opcode::text, ec);
    if (ec) {
        std::cerr << "[WS] Subscription failed: " << ec.message() << std::endl;
    }
}

void KalshiResponseManager::on_message(connection_hdl, client::message_ptr msg) {
    std::cout << "[RECV] " << msg->get_payload() << std::endl;

    mResponseProcessor->process_raw_data(msg->get_payload());
}

void KalshiResponseManager::on_fail(connection_hdl hdl) {
    client::connection_ptr conn = ws_client_.get_con_from_hdl(hdl);
    std::cerr << "[WS] Handshake failed: " << conn->get_ec().message() << std::endl;

    // Read response code (e.g., 401 Unauthorized, 403 Forbidden)
    std::cerr << "HTTP Status: " << conn->get_response_code() << "\n";
    std::cerr << "HTTP Reason: " << conn->get_response_msg() << "\n";

    // Access the response object body
    std::cerr << "HTTP Response Body: " << conn->get_response().get_body() << "\n";
}

void KalshiResponseManager::startUp(std::string access_key, std::string pem_key_path) {
    access_key_ = access_key;
    pem_key_path_ = pem_key_path;
    ws_client_.clear_access_channels(websocketpp::log::alevel::all);
    ws_client_.init_asio();

    // Configure TLS context handler for SSL connections
    ws_client_.set_tls_init_handler([](websocketpp::connection_hdl) {
        auto ctx = std::make_shared<boost::asio::ssl::context>(boost::asio::ssl::context::tlsv12_client);
        return ctx;
    });

    // Set event handlers
    ws_client_.set_open_handler(bind(&KalshiResponseManager::on_open, this, std::placeholders::_1));
    ws_client_.set_message_handler(bind(&KalshiResponseManager::on_message, this, std::placeholders::_1, std::placeholders::_2));
    ws_client_.set_fail_handler(bind(&KalshiResponseManager::on_fail, this, std::placeholders::_1));

    mResponseProcessor = ResponseProcessor::getInstance();
    
    mResponseProcessor->startUp();
}

void KalshiResponseManager::shutDown() {
    mResponseProcessor->shutDown();

    delete mResponseProcessor;
}
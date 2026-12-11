#include "MassiveMDManager.h"
#include "../Utils/enums_typedef.h"

simdjson::dom::parser MassiveMDManager::parser;
MassiveMDProcessor*  MassiveMDManager::mMDProcessor;

MassiveMDManager* MassiveMDManager::uniqueInstance = nullptr;

void MassiveMDManager::on_open(websocketpp::connection_hdl hdl, client* c) {
    std::cout << "WebSocket connection opened!" << std::endl;
    websocketpp::lib::error_code ec;
    client::connection_ptr con = c->get_con_from_hdl(hdl, ec);
 
    if (ec) {
        std::cout << "Failed to get connection pointer: " << ec.message() << std::endl;
        return;
    }
    simdjson::dom::element doc = MassiveMDManager::parser.load("/home/git_repos/Confs/massive_auth.json");
    std::stringstream ss;
    ss << R"({"action": "auth", "params": ")" << doc["key"].get_string() << R"("})"_padded;
    auto auth_message_json = ss.str();
    char *auth_message = auth_message_json.data();
    c->send(con, auth_message, websocketpp::frame::opcode::text);

    std::stringstream sub_ss;
    sub_ss << R"({"action":"subscribe","params": ")";
    
    for (Indices i : AllIndices){
        sub_ss << R"(V.I:)" << to_string(i);
        if(i != Indices::VXN) sub_ss << R"(,)";
    }

    sub_ss << R"("})"_padded;

    auto subscription_message_json = sub_ss.str();

    char *subscription_message = subscription_message_json.data();
    c->send(con, subscription_message, websocketpp::frame::opcode::text);
}

void MassiveMDManager::on_message(websocketpp::connection_hdl, client::message_ptr msg) {
    // std::cout << "Received message: " << msg->get_payload() << std::endl;
    mMDProcessor->process_raw_data(msg->get_payload());
}

void MassiveMDManager::on_fail(websocketpp::connection_hdl hdl) {
    std::cout << "WebSocket connection failed!" << std::endl;
    uniqueInstance->scheduleReconnect();
    return;
}

void MassiveMDManager::on_close(websocketpp::connection_hdl hdl) {
    std::cout << "WebSocket connection closed!" << std::endl;
    uniqueInstance->scheduleReconnect();
    return;
}

void MassiveMDManager::startUp() {
    mMDProcessor = MassiveMDProcessor::getInstance();

    mMDProcessor->startUp();
}

void MassiveMDManager::shutDown() {
    mMDProcessor->shutDown();

    delete mMDProcessor;
}

void MassiveMDManager::scheduleReconnect() {
    std::this_thread::sleep_for(std::chrono::seconds(m_backoff));
    m_backoff = std::min(m_backoff * 2, 30); // exponential backoff, max 30s

    try {
        websocketpp::lib::error_code ec;
        client::connection_ptr con = c.get_connection(uri, ec);
        if (ec) {
            std::cout << "Could not create connection because: " << ec.message() << std::endl;
            scheduleReconnect();
            return;
        }
        c.connect(con);
       
        c.run();
    } catch (websocketpp::exception const & e) {
        std::cout << "WebSocket Exception: " << e.what() << std::endl;
        scheduleReconnect();
        return;
    }
}

void MassiveMDManager::connect() {
    try {
        c.set_access_channels(websocketpp::log::alevel::all);
        c.clear_access_channels(websocketpp::log::alevel::frame_payload);
        c.set_error_channels(websocketpp::log::elevel::all);
        c.init_asio();

        c.clear_access_channels(websocketpp::log::alevel::all);
        c.clear_access_channels(websocketpp::log::alevel::frame_header);
        c.clear_access_channels(websocketpp::log::alevel::control);
      
        c.set_message_handler(&on_message);
        c.set_tls_init_handler(bind(&on_tls_init, hostname.c_str(), ::_1));
       
        c.set_open_handler(bind(&on_open, ::_1, &c));
        c.set_fail_handler(bind(&on_fail, ::_1));
        c.set_close_handler(bind(&on_close, ::_1));
        // c.set_error_channels(websocketpp::log::elevel::all);  // Enable detailed error logging
        c.set_error_channels(websocketpp::log::elevel::warn | websocketpp::log::elevel::rerror | websocketpp::log::elevel::fatal);
        websocketpp::lib::error_code ec;
        client::connection_ptr con = c.get_connection(uri, ec);
        if (ec) {
            std::cout << "Could not create connection because: " << ec.message() << std::endl;
            scheduleReconnect();
            return;
        }
        c.connect(con);
       
        c.run();
    } catch (websocketpp::exception const & e) {
        std::cout << "WebSocket Exception: " << e.what() << std::endl;
        scheduleReconnect();
        return;
    }
}

MassiveMDManager* MassiveMDManager::getInstance(){
    if(uniqueInstance == nullptr){
        uniqueInstance = new MassiveMDManager();
    }
    return uniqueInstance;
}
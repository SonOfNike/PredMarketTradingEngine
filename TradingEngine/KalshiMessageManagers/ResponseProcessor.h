#pragma once

#include "../Utils/OrderResponse.h"
#include "../Utils/ResponseQueue.h"
#include "../../../Utils/simdjson/simdjson.h"
#include "../../../Utils/pin_thread_functions.h"
#include "../SymbolIDManager/SymbolIDManager.h"
#include <atomic>

class ResponseProcessor {
private:

    simdjson::ondemand::parser parser;

    ResponseQueue* responses = nullptr;

    SymbolIDManager* mSymIDManager = nullptr;

    OrderResponse    currentOR;

    static ResponseProcessor* uniqueInstance;
    ResponseProcessor(){;}

public:

    static ResponseProcessor* getInstance();
    void startUp();
    void shutDown();
    void process_raw_data(const std::string& raw_json);
    void process_fill(simdjson::ondemand::object& obj);
    void process_order(simdjson::ondemand::object& obj);
    void write_OR();
};
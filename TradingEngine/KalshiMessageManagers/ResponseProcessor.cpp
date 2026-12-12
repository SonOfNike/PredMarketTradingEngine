#include "ResponseProcessor.h"
#include "../QueueManager/QueueManager.h"
#include <string>
#include <string_view>
#include <ctime>
#include <cstdint>
#include <iostream>

ResponseProcessor* ResponseProcessor::uniqueInstance = nullptr;

ResponseProcessor* ResponseProcessor::getInstance(){
    if(uniqueInstance == nullptr){
        uniqueInstance = new ResponseProcessor();
    }
    return uniqueInstance;
}

void ResponseProcessor::startUp(){
    responses = QueueManager::getInstance()->getResponseQueue();
    mSymIDManager = SymbolIDManager::getInstance();
}

void ResponseProcessor::shutDown(){
    
}

void ResponseProcessor::process_fill(simdjson::ondemand::object& _obj){

    std::string_view ticker;
    std::string_view side;
    std::string_view action;
    double contracts = 0;
    double price = 0;
    int64_t order_id = 0;

    if(_obj["client_order_id"].get_int64_in_string().get(order_id)) return;
    if(_obj["market_ticker"].get_string().get(ticker)) return;
    if(_obj["side"].get_string().get(side)) return;
    if(_obj["yes_price_dollars"].get_double_in_string().get(price)) return;
    if(_obj["count_fp"].get_double_in_string().get(contracts)) return;
    if(_obj["action"].get_string().get(action)) return;

    currentOR.clear();
    currentOR.m_type = ord_resp_type::TRADE_CONFIRM;
    currentOR.m_symbolId = mSymIDManager->getID(ticker);
    currentOR.m_order_id = order_id;
    currentOR.m_resp_price = Price(price * DOLLAR);
    currentOR.m_resp_quant = Price(contracts * CENTS);

    if(action == "buy") currentOR.m_side = side::BUY;
    else currentOR.m_side = side::SELL;

    write_OR();
    
}

void ResponseProcessor::process_order(simdjson::ondemand::object& _obj){

    std::string_view status;
    std::string_view ticker;
    double contracts = 0;
    double price = 0;
    int64_t order_id = 0;

    if(_obj["market_ticker"].get_string().get(ticker)) return;
    if(_obj["status"].get_string().get(status)) return;
    if(_obj["yes_price_dollars"].get_double_in_string().get(price)) return;
    if(_obj["remaining_count_fp"].get_double_in_string().get(contracts)) return;
    if(_obj["client_order_id"].get_int64_in_string().get(order_id)) return;

    if(status == "canceled") {
        currentOR.clear();
        currentOR.m_type = ord_resp_type::CANCEL_CONFIRM;
        currentOR.m_symbolId = 0;
        currentOR.m_order_id = order_id;

        write_OR();
    }
    else{
        currentOR.clear();
        currentOR.m_type = ord_resp_type::NEWORDER_CONFIRM;
        currentOR.m_symbolId = 0;
        currentOR.m_order_id = order_id;
        currentOR.m_resp_price = Price(price * DOLLAR);
        currentOR.m_resp_quant = Price(contracts * CENTS);

        write_OR();
    }
    
}

void ResponseProcessor::process_raw_data(const std::string& raw_json){
 
    // auto result = parser.parse(raw_json);

    simdjson::ondemand::document doc;
    if (parser.iterate(raw_json).get(doc)) return;

    std::string_view type;
    if (doc["type"].get_string().get(type)) return;

    simdjson::ondemand::object msg;
    doc["msg"].get(msg);

    switch(type[0]){
        case 'u': 
            process_order(msg);
            return;
        case 'f': 
            process_fill(msg);
            return;
    }

    // for(simdjson::dom::object obj : result){
    //     simdjson::dom::element type_field;
    //     if (obj["type"].get(type_field) == simdjson::SUCCESS){

    //         std::string_view type = type_field.get_string();

    //         switch(type[0]){
    //             case 'u': 
    //                 process_order(obj);
    //                 continue;
    //             case 'f': 
    //                 process_fill(obj["msg"].get_object());
    //                 continue;
    //         }
    //     }
    // }
}

void ResponseProcessor::write_OR(){
    responses->m_queue[responses->next_write_index] = currentOR;
    responses->next_write_index++;
    if(responses->next_write_index >= ORDER_RESPONSE_QUEUE_SIZE){
        responses->next_write_index = 0;
    }
}
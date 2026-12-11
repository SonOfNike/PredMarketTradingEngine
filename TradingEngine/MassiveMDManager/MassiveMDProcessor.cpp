#include "MassiveMDProcessor.h"
#include "../QueueManager/QueueManager.h"
#include "../Utils/Time_functions.h"
#include "../Utils/math_functions.h"
#include <string>
#include <string_view>
#include <ctime>
#include <cstdint>
#include <iostream>

MassiveMDProcessor* MassiveMDProcessor::uniqueInstance = nullptr;

MassiveMDProcessor* MassiveMDProcessor::getInstance(){
    if(uniqueInstance == nullptr){
        uniqueInstance = new MassiveMDProcessor();
    }
    return uniqueInstance;
}

void MassiveMDProcessor::startUp(){
    mMDQueue = QueueManager::getInstance()->getMassiveMDQueue();
}

void MassiveMDProcessor::shutDown(){

}

void MassiveMDProcessor::process_value(const simdjson::dom::object& _obj){

    std::string_view current_sym;
    double current_val = 0;
    Timestamp current_time = 0;

    auto error = _obj["val"].get(current_val)
                | _obj["T"].get(current_sym)
                | _obj["t"].get(current_time);

    if(error)
        return;

    currentVal.m_index = string_to_indices(current_sym);
    currentVal.m_price = roundToNearestCent(Price(current_val * DOLLAR));

        //Timestamp conversion
    currentVal.m_timestamp = current_time * MILLI_SECONDS;

    write_val();
}

void MassiveMDProcessor::write_val(){
    mMDQueue->m_queue[mMDQueue->next_write_index] = currentVal;
    mMDQueue->next_write_index++;
    if(mMDQueue->next_write_index >= MASSIVE_MD_QUEUE_SIZE){
        mMDQueue->next_write_index = 0;
    }
}

void MassiveMDProcessor::process_raw_data(const std::string& raw_json){
 
    simdjson::dom::parser parser;

    auto result = parser.parse(raw_json);

    if(!result.error()){
        for(simdjson::dom::object obj : result){
            simdjson::dom::element ev_field;
            if (obj["ev"].get(ev_field) == simdjson::SUCCESS){

                std::string_view type = ev_field.get_string();

                switch(type[0]){
                    case 'V': 
                        process_value(obj);
                        continue;
                }
            }
        }
    }
}
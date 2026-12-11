#include "LogManager.h"
#include <iostream>
#include "glog/logging.h"
#include "../QueueManager/QueueManager.h"

LogManager* LogManager::uniqueInstance = nullptr;

LogManager* LogManager::getInstance(){
    if(uniqueInstance == nullptr){
        uniqueInstance = new LogManager();
    }
    return uniqueInstance;
}

void LogManager::startUp(){
    mLogQueue = QueueManager::getInstance()->getLogQueue();
    mSymIDManager = SymbolIDManager::getInstance();

    next_log_read_index = mLogQueue->next_write_index.load(std::memory_order_acquire);
}

void LogManager::shutDown(){
    
}

void LogManager::run(){
    while(true){

        if(gotLog()){
            processLog();
        }
    }
}

bool LogManager::gotLog(){
    if(mLogQueue->next_write_index.load(std::memory_order_acquire) == next_log_read_index)
        return false;
    return true;
}

void LogManager::getLog(){
    currentLog = mLogQueue->m_queue[next_log_read_index];
    next_log_read_index++;
    if(next_log_read_index >= LOG_QUEUE_SIZE){
        next_log_read_index = 0;
    }
}

void LogManager::processLog(){
    getLog();

    if(currentLog.m_type == log_type::TRADE){

        if(currentLog.m_side == side::BUY){
            LOG(INFO) << "TRADE|STRAT_ID=" << currentLog.m_stratID << "|SYMBOL=" << mSymIDManager->getTicker(currentLog.m_symbolId) << 
           "|SIDE=BUY|PRICE=" << currentLog.m_price << "|QUANT=" << currentLog.m_shares << "|CURRENT_TIME=" << currentLog.m_current_time;
        }
        else{
            LOG(INFO) << "TRADE|STRAT_ID=" << currentLog.m_stratID << "|SYMBOL=" << mSymIDManager->getTicker(currentLog.m_symbolId) << 
           "|SIDE=SELL|PRICE=" << currentLog.m_price << "|QUANT=" << currentLog.m_shares << "|CURRENT_TIME=" << currentLog.m_current_time;
        }
    }
    else if(currentLog.m_type == log_type::ORDERDELAY){
        LOG(INFO) << "ORDER_LATENCY=" << currentLog.m_delay << "|CURRENT_TIME=" << currentLog.m_current_time;
    }
    else if(currentLog.m_type == log_type::MDDELAY){
        LOG(INFO) << "MD_LATENCY=" << currentLog.m_delay << "|CURRENT_TIME=" << currentLog.m_current_time;
    }
    else if(currentLog.m_type == log_type::NYSEOPEN){
        LOG(INFO) << "NYSEOPEN|SYMBOL=" << mSymIDManager->getTicker(currentLog.m_symbolId) << 
           "|PRICE=" << currentLog.m_price << "|QUANT=" << currentLog.m_shares << "|EXCHANGE=" << currentLog.m_delay << "|CODE=" << 
           currentLog.m_stratID << "|CURRENT_TIME=" << currentLog.m_current_time;
    }
    else if(currentLog.m_type == log_type::NASDOPEN){
        LOG(INFO) << "NASDOPEN|SYMBOL=" << mSymIDManager->getTicker(currentLog.m_symbolId) << 
           "|PRICE=" << currentLog.m_price << "|QUANT=" << currentLog.m_shares << "|EXCHANGE=" << currentLog.m_delay << "|CODE=" << 
           currentLog.m_stratID << "|CURRENT_TIME=" << currentLog.m_current_time;
    }
    else if(currentLog.m_type == log_type::IMBALANCE){
        LOG(INFO) << "IMBALANCE|SYMBOL=" << mSymIDManager->getTicker(currentLog.m_symbolId) << 
           "|IMB_EXCHANGE=" << currentLog.m_delay << "|IMB_PRICE=" << currentLog.m_price << 
           "|MIDPOINT=" << currentLog.m_price2 << "|PAIREDSHARES=" << currentLog.m_shares << 
           "|IMBSIZE=" << currentLog.m_shares2 << "|CURRENT_TIME=" << currentLog.m_current_time;
    }
    else if(currentLog.m_type == log_type::TRIGGER){

        LOG(INFO) << "TRIGGER|STRAT_ID=" << currentLog.m_stratID << "|SYMBOL=" << mSymIDManager->getTicker(currentLog.m_symbolId) << 
        "|IMBPRICE=" << currentLog.m_price << "|MIDPOINT=" << currentLog.m_price2 << "|IMBSHARES=" << 
        currentLog.m_shares << "|PAIREDSHARES=" << currentLog.m_shares2 << "|CURRENT_TIME=" << 
        currentLog.m_current_time;
    }
}
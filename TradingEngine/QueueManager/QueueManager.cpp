#include "QueueManager.h"

QueueManager* QueueManager::uniqueInstance = nullptr;

QueueManager* QueueManager::getInstance(){
    if(uniqueInstance == nullptr){
        uniqueInstance = new QueueManager();
    }
    return uniqueInstance;
}

void QueueManager::startUp(){
    
}

void QueueManager::shutDown(){
    
}

MassiveMDQueue* QueueManager::getMassiveMDQueue(){
    return &massive_md;
}

KalshiMDQueue* QueueManager::getKalshiMDQueue(){
    return &kalshi_md;
}

LogQueue* QueueManager::getLogQueue(){
    return &logs;
}

ErrorQueue* QueueManager::getErrorQueue(){
    return &errors;
}

RequestQueue* QueueManager::getRequestQueue(){
    return &requests;
}

ResponseQueue* QueueManager::getResponseQueue(){
    return &responses;
}

bool QueueManager::gotMassiveMD(ValUpdate& newValUp, const int32_t& read_index){
    if(massive_md.next_write_index.load(std::memory_order_acquire) == read_index)
        return false;

    newValUp = massive_md.m_queue[read_index];
    return true;
}

bool QueueManager::gotResponse(OrderResponse& newResponse, const int32_t read_index){
    if(responses.next_write_index.load(std::memory_order_acquire) == read_index)
        return false;

    newResponse = responses.m_queue[read_index];
    return true;
}

bool QueueManager::gotError(OrderResponse& newResponse, const int32_t read_index){
    if(errors.next_write_index.load(std::memory_order_acquire) == read_index)
        return false;

    newResponse = errors.m_queue[read_index];
    return true;
}
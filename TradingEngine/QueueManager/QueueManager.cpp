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
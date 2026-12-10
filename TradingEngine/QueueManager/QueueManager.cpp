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
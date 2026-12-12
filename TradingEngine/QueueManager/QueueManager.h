#pragma once

#include "../Utils/enums_typedef.h"
#include "../Utils/ErrorQueue.h"
#include "../Utils/MassiveMDQueue.h"
#include "../Utils/KalshiMDQueue.h"
#include "../Utils/RequestQueue.h"
#include "../Utils/ResponseQueue.h"
#include "../Utils/LogQueue.h"
#include <unordered_map>
#include <string_view>
#include <string>



class QueueManager {
private:

    static QueueManager* uniqueInstance;
    QueueManager(){;}

    ErrorQueue errors;
    KalshiMDQueue kalshi_md;
    LogQueue logs;
    MassiveMDQueue massive_md;
    RequestQueue requests;
    ResponseQueue responses;

public:
    
    static QueueManager* getInstance();

    MassiveMDQueue* getMassiveMDQueue();
    KalshiMDQueue* getKalshiMDQueue();
    LogQueue* getLogQueue();
    RequestQueue* getRequestQueue();
    ResponseQueue* getResponseQueue();
    ErrorQueue* getErrorQueue();

    bool gotMassiveMD(ValUpdate& newValUp, const int32_t& read_index);
    bool gotResponse(OrderResponse& newResponse, const int32_t read_index);
    bool gotError(OrderResponse& newResponse, const int32_t read_index);
    void startUp();
    void shutDown();
};
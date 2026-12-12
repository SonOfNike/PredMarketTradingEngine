#pragma once

#include "../Utils/enums_typedef.h"
#include "../QueueManager/QueueManager.h"

class IndexManager{

    Price sp_price;
    Price nq_price;
    Price vix_nq_price;
    Price vix_price;
    Price vix1d_price;

    int64_t expiration_time;

    QueueManager* mQueueManager = nullptr;

    int32_t error_read_index = 0;
    int32_t response_read_index = 0;
    int32_t massive_md_read_index = 0;

    ValUpdate currentValUpdate;
    OrderResponse currentKalshiResponse;

    SymbolId min;
    SymbolId max;

    // std::array<NQManager> m_nq_managers;
    // std::array<SPManager> m_sp_managers;

    void notifyNQMans();
    void notifySPMans();

public:

    void startUp();

    void run();
    void processMassiveMD();
    void processKalshiResponse();
    void processKalshiError();
    void processKalshiMD();

    void registerNQMan();
    void registerSPMan();

};
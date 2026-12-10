#pragma once

#include "../PredMarketUtils/enums_typedef.h"

class IndexManager{

    Price sp_price;
    Price nq_price;
    Price vix_nq_price;
    Price vix_price;
    Price vix1d_price;

    int64_t expiration_time;

    symbolID min;
    symbolID max;

    std::array<NQManager> m_nq_managers;
    std::array<SPManager> m_sp_managers;

    void notifyNQMans();
    void notifySPMans();

public:

    void registerNQMan();
    void registerSPMan();


};
#pragma once

#include "../PredMarketUtils/ReqShmem.h"
#include "../PredMarketUtils/ErrorShmem.h"
#include "../PredMarketUtils/OrderRequest.h"
#include "../PredMarketUtils/OrderResponse.h"
#include <mutex>
#include <unordered_map>

class ShmemManager {
private:
    ReqShmem* req_shmem = nullptr;
    int32_t next_req_read_index[TRADE_WTHREADS];

    ErrorShmem* error_shmem = nullptr;

    static ShmemManager* uniqueInstance;
    ShmemManager(){;}

public:
    static ShmemManager* getInstance();
    void startUp();
    void shutDown();
    bool gotReq(const int& index);
    void getReq(OrderRequest& newReq, const int& index);
    void write_error(const OrderResponse& _response, const int& index);
};
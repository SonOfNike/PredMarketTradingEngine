#pragma once

#include "globals.h"
#include "OrderResponse.h"
#include <atomic>

struct ResponseQueue{
    std::atomic<int32_t> next_write_index = 0;
    OrderResponse m_queue[ORDER_RESPONSE_QUEUE_SIZE];
};
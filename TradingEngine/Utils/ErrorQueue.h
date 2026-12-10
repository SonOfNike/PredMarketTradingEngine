#pragma once

#include "globals.h"
#include "OrderResponse.h"
#include <atomic>

struct ErrorQueue{
    std::atomic<int32_t> next_write_index = 0;
    OrderResponse m_queue[ERROR_QUEUE_SIZE];
};
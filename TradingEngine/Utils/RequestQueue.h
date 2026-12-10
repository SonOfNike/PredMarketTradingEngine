#pragma once

#include "globals.h"
#include "Request.h"
#include <atomic>

struct RequestQueue{
    std::atomic<int32_t> next_write_index = 0;
    Request m_queue[REQUEST_QUEUE_SIZE];
};
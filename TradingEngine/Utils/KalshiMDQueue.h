#pragma once

#include "globals.h"
#include "KalshiMDUpdate.h"
#include <atomic>

struct KalshiMDQueue{
    std::atomic<int32_t> next_write_index = 0;
    KalshiMDUpdate m_queue[KALSHI_MD_QUEUE_SIZE];
};
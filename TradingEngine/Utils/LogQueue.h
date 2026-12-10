#pragma once

#include "globals.h"
#include "LogItem.h"
#include <atomic>

struct LogQueue{
    std::atomic<int32_t> next_write_index = 0;
    LogItem m_queue[LOG_QUEUE_SIZE];
};
#pragma once

#include "globals.h"
#include "ValUpdate.h"
#include <atomic>

struct MassiveMDQueue{
    std::atomic<int32_t> next_write_index = 0;
    ValUpdate m_queue[MASSIVE_MD_QUEUE_SIZE];
};
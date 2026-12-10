#pragma once

#include "enums_typedef.h"

static const Price CENTS = 100;
static const Price DOLLAR = 100 * CENTS;
static const int32_t MASSIVE_MD_QUEUE_SIZE = 8192;
static const int32_t KALSHI_MD_QUEUE_SIZE = 8192;
static const int32_t LOG_QUEUE_SIZE = 1024;
static const int32_t ORDER_RESPONSE_QUEUE_SIZE = 256;
static const int32_t ERROR_QUEUE_SIZE = 256;
static const int32_t REQUEST_QUEUE_SIZE = 256;

// static const int32_t TRADE_WTHREADS = 8;

static const Timestamp MICRO_SECONDS = 1000;
static const Timestamp MILLI_SECONDS = 1000 * MICRO_SECONDS;
static const Timestamp SECONDS = MILLI_SECONDS * 1000;
static const Timestamp MINUTES = SECONDS * 60;
static const Timestamp HOURS = MINUTES * 60;
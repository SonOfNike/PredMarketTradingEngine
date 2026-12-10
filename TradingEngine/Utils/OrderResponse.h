#pragma once

#include "enums_typedef.h"

enum class ord_resp_type {NEWORDER_CONFIRM, MODORDER_CONFIRM, CANCEL_CONFIRM, TRADE_CONFIRM, ORDER_REJECT, CANCEL_REJECT, MOD_REJECT, NONE};

struct alignas(64) OrderResponse{
    Price m_resp_price = 0;
    MyOrderId m_order_id = 0;
    Shares m_resp_quant = 0;
    SymbolId m_symbolId = 0;
    side m_side = side::NONE;
    ord_resp_type m_type = ord_resp_type::NONE;

    void clear(){
        m_resp_price = 0;
        m_resp_quant = 0;
        m_order_id = 0;
        m_symbolId = 0;
        m_side = side::NONE;
        m_type = ord_resp_type::NONE;
    }
};
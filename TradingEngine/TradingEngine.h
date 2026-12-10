#pragma once

#include "SymbolIDManager/SymbolIDManager.h"
#include "QueueManager/QueueManager.h"
#include <vector>



class TradingEngine {
    // singletons
    SymbolIDManager* mSymIDManager;
    QueueManager* mQueueManager;
    // TimeManager* mTimeManager;

    // MDupdate    currentMD[5];
    // Response    currentResp[5];
    // Timeout     currentTimeout[5];
    // Timestamp   currentTime[5] = {0,0,0,0,0};

    // std::array<ThreadContext, TRADE_WTHREADS> mThreadContexts;

    // // std::vector<StrategyManager> m_strat_managers;
    // // std::vector<SymbolManager> m_symbol_managers;

    // std::vector<SymbolStrat> m_symbol_strats;

public:
    TradingEngine(){;}
    ~TradingEngine(){;}
    void startUp();
    void shutDown();
    // void run(const int& index);
    // void processMD(const int& index);
    // void processResp(const int& index);
    // void processTimeout(const int& index);
};
#pragma once

#include "SymbolIDManager/SymbolIDManager.h"
#include "QueueManager/QueueManager.h"
#include "LogManager/LogManager.h"
#include "MassiveMDManager/MassiveMDManager.h"
#include "KalshiRequestManager/KalshiRequestManager.h"
#include "KalshiMessageManagers/KalshiMDManager.h"
#include "KalshiMessageManagers/KalshiResponseManager.h"
#include "IndexContractTrading/IndexManager.h"
#include <vector>



class TradingEngine {
    // singletons
    SymbolIDManager* mSymIDManager = nullptr;
    QueueManager* mQueueManager = nullptr;
    LogManager* mLogManager = nullptr;
    MassiveMDManager* mMassiveMDManager = nullptr;
    KalshiRequestManager* mKalshiRequestManager = nullptr;
    KalshiMDManager* mKalshiMDManager = nullptr;
    KalshiResponseManager* mKalshiResponseManager = nullptr;
    // TimeManager* mTimeManager;

    // MDupdate    currentMD[5];
    // Response    currentResp[5];
    // Timeout     currentTimeout[5];
    // Timestamp   currentTime[5] = {0,0,0,0,0};

    // std::array<ThreadContext, TRADE_WTHREADS> mThreadContexts;

    // // std::vector<StrategyManager> m_strat_managers;
    // // std::vector<SymbolManager> m_symbol_managers;

    // std::vector<SymbolStrat> m_symbol_strats;
    std::vector<IndexManager> m_index_man;

public:
    TradingEngine(){;}
    ~TradingEngine(){;}
    void startUp();
    void shutDown();
    void loadStrategies();
    void startThreads();
    // void run(const int& index);
    // void processMD(const int& index);
    // void processResp(const int& index);
    // void processTimeout(const int& index);
};
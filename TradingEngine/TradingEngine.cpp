#include "TradingEngine.h"
#include <iostream>

void TradingEngine::startUp(){
    mSymIDManager = SymbolIDManager::getInstance();
    mQueueManager = QueueManager::getInstance();
    mLogManager = LogManager::getInstance();
    mMassiveMDManager = MassiveMDManager::getInstance();
    mKalshiRequestManager = KalshiRequestManager::getInstance();
    mKalshiMDManager = KalshiMDManager::getInstance();
    mKalshiResponseManager = KalshiResponseManager::getInstance();
    // mTimeManager = TimeManager::getInstance();

    const std::string WS_URI = "wss://external-api-ws.kalshi.com/trade-api/ws/v2";
    const std::string ACCESS_KEY = "5ceeecd1-df90-49a9-b8d6-4e493748c95c";
    const std::string PRIVATE_KEY_PATH = "/home/git_repos/predictionMarkets/PredMarketMD/kalshi_private_key.pem";

    mSymIDManager->startUp();
    mQueueManager->startUp();
    mLogManager->startUp();
    mMassiveMDManager->startUp();
    mKalshiRequestManager->startUp(ACCESS_KEY,
            PRIVATE_KEY_PATH,
            "https://external-api.kalshi.com");
    mKalshiMDManager->startUp(ACCESS_KEY,
            PRIVATE_KEY_PATH);
    mKalshiResponseManager->startUp(ACCESS_KEY,
            PRIVATE_KEY_PATH);
    // mRMManager->startUp();
    // mTimeManager->startUp();

    
}

void TradingEngine::shutDown(){
    // mShmemManager->shutDown();
    // mRMManager->shutDown();
    mKalshiResponseManager->shutDown();
    mKalshiRequestManager->shutDown();
    mMassiveMDManager->shutDown();
    mLogManager->shutDown();
    mQueueManager->shutDown();
    mSymIDManager->shutDown();
    // mTimeManager->shutDown();

    // delete mShmemManager;
    // delete mRMManager;
    delete mKalshiResponseManager;
    delete mKalshiRequestManager;
    delete mMassiveMDManager;
    delete mLogManager;
    delete mQueueManager;
    delete mSymIDManager;
    // delete mTimeManager;
}

void TradingEngine::startThreads(){

    const std::string WS_URI = "wss://external-api-ws.kalshi.com/trade-api/ws/v2";
    const std::string RM_URI = "wss://user-ws.kalshi.com/trade-api/ws/v2";
    
    std::thread t1(&LogManager::run, mLogManager);
    std::thread t2(&MassiveMDManager::connect, mMassiveMDManager);
    std::thread t3(&KalshiRequestManager::run, mKalshiRequestManager);
    std::thread t4(&KalshiMDManager::connect, mKalshiMDManager, WS_URI);
    std::thread t5(&KalshiResponseManager::connect, mKalshiResponseManager, RM_URI);
}

void TradingEngine::loadStrategies(){
    
}
// void TradingEngine::run(const int& index){
//     while(true){

//         if(mShmemManager->gotResp(index)) [[unlikely]]{
//             processResp(index);
//         }
//         else if(mTimeManager->gotTimeout(mThreadContexts[index].currentTime, index))[[unlikely]]{
//             processTimeout(index);
//         }
//         else if(mShmemManager->gotMD(index))[[likely]]{
//             processMD(index);
//         }

//     }
// }

// void TradingEngine::processResp(const int& index){
//     mShmemManager->getResp(mThreadContexts[index].currentResp, index);
//     m_symbol_strats[mThreadContexts[index].currentResp.m_symbolId].m_strat_man.processResp(mThreadContexts[index].currentResp, index);
// }

// void TradingEngine::processMD(const int& index){
//     auto& ctx = mThreadContexts[index];
//     mShmemManager->getMD(ctx.currentMD, index);

//     const auto& md = ctx.currentMD;
//     auto& symbol = m_symbol_strats[md.m_symbolId].m_sym_man;
//     auto& strategy = m_symbol_strats[md.m_symbolId].m_strat_man;

//     switch(md.m_type){
//         case md_type::QUOTE:
//             symbol.gotQuote(md);
//             strategy.gotQuote();
//             break;
//         case md_type::PRINT:
//             symbol.gotPrint(md);
//             strategy.gotPrint();
//             break;
//         case md_type::NYSEOPEN:
//             symbol.gotNYSEOpen(md);
//             strategy.gotPrint();
//             break;
//         case md_type::NASDOPEN:
//             symbol.gotNASDOpen(md);
//             strategy.gotPrint();
//             break;
//         case md_type::IMBALANCE:
//             symbol.gotImbalance(md);
//             strategy.gotImbalance();
//             break;
//         case md_type::SIGIMB:
//             symbol.gotSigImbalance(md);
//             strategy.gotImbalance();
//             break;
//     }

//     mThreadContexts[index].currentTime = mThreadContexts[index].currentMD.m_timestamp;
// }

// void TradingEngine::processTimeout(const int& index){
//     auto& curTimeout = mThreadContexts[index].currentTimeout;

//     mTimeManager->getTimeout(curTimeout, index);
//     m_symbol_strats[curTimeout.m_sym_id].m_strat_man.gotTimeout(curTimeout.m_strat_id);
// }
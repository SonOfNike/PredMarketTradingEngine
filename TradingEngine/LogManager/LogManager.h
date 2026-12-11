#pragma once

#include "../Utils/LogQueue.h"
#include "../Utils/LogItem.h"
#include "../SymbolIDManager/SymbolIDManager.h"

class LogManager {
private:
    // singletons
    LogQueue* mLogQueue = nullptr;
    int32_t next_log_read_index;
    SymbolIDManager* mSymIDManager = nullptr;

    LogItem    currentLog;

    static LogManager* uniqueInstance;
    LogManager(){;}

public:
    static LogManager* getInstance();
    bool gotLog();
    void startUp();
    void shutDown();
    void run();
    void getLog();
    void processLog();
};
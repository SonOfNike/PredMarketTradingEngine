cmake_minimum_required(VERSION 3.10.0)
project(TradingEngine VERSION 0.1.0 LANGUAGES C CXX)

find_package(OpenSSL REQUIRED)
find_package(CURL REQUIRED)
find_package(glog REQUIRED PATHS ../../glog/build/)

# Path to the websocketpp library
set(WEBSOCKETPP_PATH /home/git_repos/websocketpp)

add_executable(TradingEngine 
    main.cpp
    TradingEngine.cpp
    SymbolIDManager/SymbolIDManager.cpp
    QueueManager/QueueManager.cpp
    LogManager/LogManager.cpp
    MassiveMDManager/MassiveMDManager.cpp
    MassiveMDManager/MassiveMDProcessor.cpp
    KalshiRequestManager/KalshiRequestManager.cpp
    KalshiMessageManagers/KalshiResponseManager.cpp
    KalshiMessageManagers/ResponseProcessor.cpp
    KalshiMessageManagers/KalshiMDManager.cpp
    KalshiMessageManagers/KalshiSigner.cpp
    IndexContractTrading/IndexManager.cpp
    ../../Utils/pin_thread_functions.cpp
    ../../Utils/simdjson/simdjson.cpp)

target_link_libraries(TradingEngine PRIVATE OpenSSL::SSL OpenSSL::Crypto)
target_link_libraries(TradingEngine PRIVATE CURL::libcurl)
target_link_libraries(TradingEngine PRIVATE glog::glog)
target_include_directories(TradingEngine PUBLIC
        ${WEBSOCKETPP_PATH}
    )

include(CTest)
enable_testing()

set_property(TARGET TradingEngine PROPERTY CXX_STANDARD 17)
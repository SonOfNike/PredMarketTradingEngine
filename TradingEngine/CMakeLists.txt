cmake_minimum_required(VERSION 3.10.0)
project(TradingEngine VERSION 0.1.0 LANGUAGES C CXX)

find_package(OpenSSL REQUIRED)
find_package(glog REQUIRED PATHS ../../glog/build/)

add_executable(TradingEngine 
    main.cpp
    TradingEngine.cpp
    SymbolIDManager/SymbolIDManager.cpp
    QueueManager/QueueManager.cpp
    ../../Utils/pin_thread_functions.cpp
    ../../Utils/simdjson/simdjson.cpp)

target_link_libraries(TradingEngine PRIVATE OpenSSL::SSL OpenSSL::Crypto)
target_link_libraries(TradingEngine PRIVATE glog::glog)

include(CTest)
enable_testing()

set_property(TARGET TradingEngine PROPERTY CXX_STANDARD 20)
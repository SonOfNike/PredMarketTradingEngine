cmake_minimum_required(VERSION 3.10.0)
project(KalshiREST VERSION 0.1.0 LANGUAGES C CXX)

find_package(OpenSSL REQUIRED)
find_package(CURL REQUIRED)
find_package(glog REQUIRED PATHS ../../glog/build/)

# Path to the websocketpp library
set(WEBSOCKETPP_PATH /home/git_repos/websocketpp)

add_executable(KalshiREST main.cpp
                         ReqEngine.cpp
                         ShmemManager.cpp
                         ../../Utils/simdjson/simdjson.cpp)

target_link_libraries(KalshiREST PRIVATE OpenSSL::SSL OpenSSL::Crypto)
target_link_libraries(KalshiREST PRIVATE CURL::libcurl)
target_link_libraries(KalshiREST PRIVATE glog::glog)
target_include_directories(KalshiREST PUBLIC
        ${WEBSOCKETPP_PATH}
    )

include(CTest)
enable_testing()

set_property(TARGET KalshiREST PROPERTY CXX_STANDARD 17)
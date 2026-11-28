#include <iostream>
#include <chrono>
#include "ReqEngine.h"

ReqEngine       gReqEngine;

int main() {
    // 1. Initialize core components
    curl_global_init(CURL_GLOBAL_DEFAULT);

    const std::string WS_URI = "wss://external-api-ws.kalshi.com/trade-api/ws/v2";
    const std::string ACCESS_KEY = "5ceeecd1-df90-49a9-b8d6-4e493748c95c";
    const std::string PRIVATE_KEY_PATH = "/home/git_repos/predictionMarkets/PredMarketMD/kalshi_private_key.pem";

    gReqEngine.startUp(ACCESS_KEY,
            PRIVATE_KEY_PATH,
            "https://external-api.kalshi.com");

    gReqEngine.run();

    gReqEngine.shutDown();

    return 0;
}
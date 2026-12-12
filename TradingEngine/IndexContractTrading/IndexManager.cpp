#include "IndexManager.h"

void IndexManager::run(){
    while(true){
        if(mQueueManager->gotResponse(currentKalshiResponse, response_read_index)){
            processKalshiResponse();
        }
        else if(mQueueManager->gotError(currentKalshiResponse, error_read_index)){
            processKalshiError();
        }
        else if(mQueueManager->gotMassiveMD(currentValUpdate, massive_md_read_index)){
            processMassiveMD();
        }
    }
}

void IndexManager::processMassiveMD(){
    massive_md_read_index++;
    if(massive_md_read_index >= MASSIVE_MD_QUEUE_SIZE){
        massive_md_read_index = 0;
    }

    switch(currentValUpdate.m_index){
        case Indices::SPX:
            sp_price = currentValUpdate.m_price;
            break;
        case Indices::NDX:
            nq_price = currentValUpdate.m_price;
            break;
        case Indices::VIX:
            vix_price = currentValUpdate.m_price;
            break;
        case Indices::VIX1D:
            vix1d_price = currentValUpdate.m_price;
            break;
        case Indices::VXN:
            vix_nq_price = currentValUpdate.m_price;
            break;
    }
}

void IndexManager::processKalshiResponse(){
    response_read_index++;
    if(response_read_index >= ORDER_RESPONSE_QUEUE_SIZE){
        response_read_index = 0;
    }

}

void IndexManager::processKalshiError(){
    error_read_index++;
    if(error_read_index >= ERROR_QUEUE_SIZE){
        error_read_index = 0;
    }
}
#pragma once

#include "../Utils/ValUpdate.h"
#include "../Utils/MassiveMDQueue.h"
#include "../../Utils/simdjson/simdjson.h"

class MassiveMDProcessor {
private:

    MassiveMDQueue* mMDQueue = nullptr;

    ValUpdate    currentVal;

    static MassiveMDProcessor* uniqueInstance;
    MassiveMDProcessor(){;}

public:

    static MassiveMDProcessor* getInstance();
    void startUp();
    void shutDown();
    void process_raw_data(const std::string& raw_json);
    void process_value(const simdjson::dom::object& obj);
    void write_val();
};
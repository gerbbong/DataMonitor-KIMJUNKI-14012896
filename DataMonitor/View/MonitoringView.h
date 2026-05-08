#pragma once
#include "../Controller/DataManager.h"

class MonitoringView {
    DataManager& dm;
public:
    explicit MonitoringView(DataManager& dm) : dm(dm) {}
    void run();
};

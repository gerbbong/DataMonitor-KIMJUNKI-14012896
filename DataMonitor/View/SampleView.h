#pragma once
#include "../Controller/DataManager.h"
#include "../Controller/SampleController.h"

class SampleView {
    DataManager&     dm;
    SampleController& ctrl;
public:
    SampleView(DataManager& dm, SampleController& ctrl)
        : dm(dm), ctrl(ctrl) {}

    void run();

private:
    void registerFlow();
    void listFlow();
    void searchFlow();
    void printSampleTable(const std::vector<Sample>& list);
};

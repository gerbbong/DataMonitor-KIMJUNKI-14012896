#pragma once
#include "../Controller/DataManager.h"
#include "../Controller/OrderController.h"
#include "../Controller/SampleController.h"

class OrderView {
    DataManager&     dm;
    OrderController& orderCtrl;
    SampleController& sampleCtrl;
public:
    OrderView(DataManager& dm, OrderController& orderCtrl, SampleController& sampleCtrl)
        : dm(dm), orderCtrl(orderCtrl), sampleCtrl(sampleCtrl) {}

    void run();

private:
    void reserveFlow();
    void approveRejectFlow();
    void printOrderTable(const std::vector<Order>& list);
};

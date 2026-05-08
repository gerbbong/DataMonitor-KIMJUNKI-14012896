#pragma once
#include <string>
#include <vector>
#include "DataManager.h"
#include "../Model/Order.h"

struct ReleaseResult {
    bool        success = false;
    std::string message;
};

class ReleaseController {
    DataManager& dm;
public:
    explicit ReleaseController(DataManager& dm) : dm(dm) {}

    std::vector<Order> getConfirmedOrders() const;
    ReleaseResult      releaseOrder(const std::string& orderNumber);
};

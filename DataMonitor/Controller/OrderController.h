#pragma once
#include <string>
#include <vector>
#include "DataManager.h"
#include "../Model/Order.h"

struct OrderResult {
    bool        success = false;
    std::string message;
    std::string newStatus;
};

class OrderController {
    DataManager& dm;
public:
    explicit OrderController(DataManager& dm) : dm(dm) {}

    OrderResult          createOrder(const std::string& customer,
                                     const std::string& sampleId,
                                     int quantity);
    std::vector<Order>   getReservedOrders()  const;
    OrderResult          approveOrder(const std::string& orderNumber);
    OrderResult          rejectOrder(const std::string& orderNumber);
};

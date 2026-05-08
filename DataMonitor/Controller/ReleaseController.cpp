#include "ReleaseController.h"
#include <mutex>

std::vector<Order> ReleaseController::getConfirmedOrders() const {
    std::lock_guard<std::mutex> lk(dm.mtx);
    std::vector<Order> result;
    for (const auto& o : dm.orders)
        if (o.status == OrderStatus::CONFIRMED)
            result.push_back(o);
    return result;
}

ReleaseResult ReleaseController::releaseOrder(const std::string& orderNumber) {
    std::lock_guard<std::mutex> lk(dm.mtx);

    Order* order = dm.findOrder(orderNumber);
    if (!order)
        return { false, "주문을 찾을 수 없습니다: " + orderNumber };
    if (order->status != OrderStatus::CONFIRMED)
        return { false, "CONFIRMED 상태의 주문만 출고 처리할 수 있습니다." };

    order->status = OrderStatus::RELEASE;
    dm.save();
    return { true, "출고 완료 - " + orderNumber };
}

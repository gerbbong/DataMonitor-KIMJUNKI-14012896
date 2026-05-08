#include "OrderController.h"
#include <mutex>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <algorithm>

static std::string currentTimeStr() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    struct tm tm_info;
#ifdef _WIN32
    localtime_s(&tm_info, &t);
#else
    localtime_r(&t, &tm_info);
#endif
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm_info);
    return buf;
}

static int activeOrderCount(const std::vector<Order>& orders) {
    int cnt = 0;
    for (const auto& o : orders)
        if (o.status != OrderStatus::REJECTED && o.status != OrderStatus::RELEASE)
            ++cnt;
    return cnt;
}

OrderResult OrderController::createOrder(
    const std::string& customer,
    const std::string& sampleId,
    int quantity)
{
    std::lock_guard<std::mutex> lk(dm.mtx);

    if (customer.empty())
        return { false, "고객명을 입력해주세요." };
    if (!dm.findSample(sampleId))
        return { false, "존재하지 않는 시료 ID: " + sampleId };
    if (quantity <= 0)
        return { false, "주문 수량은 1 이상이어야 합니다." };

    int active = activeOrderCount(dm.orders);
    if (active >= 100)
        return { false, "주문 최대 수(100개)를 초과하여 시스템이 거절합니다." };

    Order o;
    o.orderNumber = dm.nextOrderNum();
    o.customer    = customer;
    o.sampleId    = sampleId;
    o.quantity    = quantity;
    o.status      = OrderStatus::RESERVED;
    o.createdAt   = currentTimeStr();

    dm.orders.push_back(o);
    dm.save();

    return { true, "주문 접수 완료 (" + o.orderNumber + ")", "RESERVED" };
}

std::vector<Order> OrderController::getReservedOrders() const {
    std::lock_guard<std::mutex> lk(dm.mtx);
    std::vector<Order> result;
    for (const auto& o : dm.orders)
        if (o.status == OrderStatus::RESERVED)
            result.push_back(o);
    return result;
}

OrderResult OrderController::approveOrder(const std::string& orderNumber) {
    std::lock_guard<std::mutex> lk(dm.mtx);

    Order* order = dm.findOrder(orderNumber);
    if (!order)
        return { false, "주문을 찾을 수 없습니다: " + orderNumber };
    if (order->status != OrderStatus::RESERVED)
        return { false, "RESERVED 상태의 주문만 승인할 수 있습니다." };

    Sample* sample = dm.findSample(order->sampleId);
    if (!sample)
        return { false, "연결된 시료를 찾을 수 없습니다." };

    if (sample->inventory >= order->quantity) {
        // 재고 충분 → 즉시 CONFIRMED
        sample->inventory -= order->quantity;
        order->status = OrderStatus::CONFIRMED;
        dm.save();
        return { true, "재고 충분 - 즉시 CONFIRMED 처리", "CONFIRMED" };
    } else {
        // 재고 부족 → 생산라인 등록
        int shortage       = order->quantity - sample->inventory;
        int qtyToProduce   = (int)std::ceil((double)shortage / (sample->yieldRate * 0.9));
        double totalTime   = qtyToProduce * sample->avgProductionTime; // sec (1sec=1min)

        ProductionItem item;
        item.orderNumber       = order->orderNumber;
        item.sampleId          = order->sampleId;
        item.quantityNeeded    = shortage;
        item.quantityToProduce = qtyToProduce;
        item.startTime         = 0.0; // ProductionController가 시작 시점 설정
        item.totalTime         = totalTime;
        item.quantityProduced  = 0;

        dm.productionQueue.push_back(item);
        order->status = OrderStatus::PRODUCING;
        dm.save();

        std::ostringstream msg;
        msg << "재고 부족 - 생산라인 등록 (부족:" << shortage
            << "ea, 생산예정:" << qtyToProduce << "ea, 소요:" << totalTime << "초)";
        return { true, msg.str(), "PRODUCING" };
    }
}

OrderResult OrderController::rejectOrder(const std::string& orderNumber) {
    std::lock_guard<std::mutex> lk(dm.mtx);

    Order* order = dm.findOrder(orderNumber);
    if (!order)
        return { false, "주문을 찾을 수 없습니다: " + orderNumber };
    if (order->status != OrderStatus::RESERVED)
        return { false, "RESERVED 상태의 주문만 거절할 수 있습니다." };

    order->status = OrderStatus::REJECTED;
    dm.save();
    return { true, "주문 거절 완료", "REJECTED" };
}

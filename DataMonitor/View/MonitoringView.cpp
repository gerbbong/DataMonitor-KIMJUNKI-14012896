#include "MonitoringView.h"
#include "ViewUtils.h"
#include <iostream>
#include <iomanip>
#include <mutex>
#include <map>

void MonitoringView::run() {
    clearScreen();
    std::lock_guard<std::mutex> lk(dm.mtx);

    printTitle("          모니터링          ");

    // 주문 상태별 카운트
    int cntReserved = 0, cntProducing = 0, cntConfirmed = 0, cntRelease = 0;
    for (const auto& o : dm.orders) {
        switch (o.status) {
            case OrderStatus::RESERVED:  ++cntReserved;  break;
            case OrderStatus::PRODUCING: ++cntProducing; break;
            case OrderStatus::CONFIRMED: ++cntConfirmed; break;
            case OrderStatus::RELEASE:   ++cntRelease;   break;
            default: break;
        }
    }

    std::cout << "\n  [주문량 현황]\n";
    printLine('-');
    std::cout << std::left
              << "  " << std::setw(14) << "RESERVED"  << cntReserved  << "건\n"
              << "  " << std::setw(14) << "PRODUCING"  << cntProducing << "건\n"
              << "  " << std::setw(14) << "CONFIRMED"  << cntConfirmed << "건\n"
              << "  " << std::setw(14) << "RELEASE"    << cntRelease   << "건\n";

    // 시료별 재고 현황
    std::cout << "\n  [시료별 재고 현황]\n";
    printLine('-');
    std::cout << std::left
              << "  " << std::setw(8)  << "시료ID"
              << std::setw(22) << "시료명"
              << std::setw(10) << "재고"
              << std::setw(10) << "미완주문"
              << "상태\n";
    printLine('-');

    for (const auto& s : dm.samples) {
        // 미완료 주문량 (RESERVED + PRODUCING)
        int demand = 0;
        for (const auto& o : dm.orders) {
            if (o.sampleId == s.id &&
                (o.status == OrderStatus::RESERVED || o.status == OrderStatus::PRODUCING))
                demand += o.quantity;
        }

        std::string statusStr;
        if      (s.inventory == 0)           statusStr = "[고갈]";
        else if (s.inventory < demand)       statusStr = "[부족]";
        else                                  statusStr = "[여유]";

        std::cout << "  " << std::setw(8)  << s.id
                  << std::setw(22) << s.name
                  << std::setw(10) << (std::to_string(s.inventory) + " ea")
                  << std::setw(10) << (std::to_string(demand) + " ea")
                  << statusStr << "\n";
    }

    // 상태별 주문 상세 목록
    auto printStatusList = [&](OrderStatus st, const std::string& label) {
        std::vector<Order> list;
        for (const auto& o : dm.orders)
            if (o.status == st) list.push_back(o);
        if (list.empty()) return;

        std::cout << "\n  [" << label << " 주문 목록]\n";
        printLine('-');
        for (const auto& o : list) {
            std::cout << "  " << o.orderNumber << " | " << o.customer
                      << " | " << o.sampleId << " | " << o.quantity << "ea"
                      << " | " << o.createdAt << "\n";
        }
    };

    printStatusList(OrderStatus::RESERVED,  "RESERVED");
    printStatusList(OrderStatus::PRODUCING, "PRODUCING");
    printStatusList(OrderStatus::CONFIRMED, "CONFIRMED");
    printStatusList(OrderStatus::RELEASE,   "RELEASE");

    pausePrompt();
}

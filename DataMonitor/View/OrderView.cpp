#include "OrderView.h"
#include "ViewUtils.h"
#include <iostream>
#include <iomanip>
#include <mutex>

void OrderView::printOrderTable(const std::vector<Order>& list) {
    if (list.empty()) { std::cout << "  (해당 주문이 없습니다)\n"; return; }
    std::cout << std::left
              << "  " << std::setw(11) << "주문번호"
              << std::setw(14) << "고객명"
              << std::setw(9)  << "시료ID"
              << std::setw(8)  << "수량"
              << std::setw(12) << "상태"
              << "접수일시\n";
    printLine('-');
    for (const auto& o : list) {
        std::cout << "  " << std::setw(11) << o.orderNumber
                  << std::setw(14) << o.customer
                  << std::setw(9)  << o.sampleId
                  << std::setw(8)  << o.quantity
                  << std::setw(12) << orderStatusToStr(o.status)
                  << o.createdAt << "\n";
    }
}

void OrderView::reserveFlow() {
    clearScreen();
    printTitle("       주문 접수      ");

    // 시료 목록 표시
    auto samples = sampleCtrl.getAllSamples();
    if (samples.empty()) {
        std::cout << "  등록된 시료가 없습니다. 먼저 시료를 등록해주세요.\n";
        pausePrompt(); return;
    }
    std::cout << "  [등록된 시료]\n";
    for (const auto& s : samples)
        std::cout << "  " << s.id << " - " << s.name << " (재고: " << s.inventory << " ea)\n";
    printLine('-');

    std::string customer  = readLine("  고객명      : ");
    std::string sampleId  = readLine("  시료 ID     : ");
    std::string qtyStr    = readLine("  주문 수량   : ");

    if (customer.empty() || sampleId.empty()) {
        std::cout << "  취소되었습니다.\n"; pausePrompt(); return;
    }

    int qty = 0;
    try { qty = std::stoi(qtyStr); } catch (...) { qty = 0; }

    auto result = orderCtrl.createOrder(customer, sampleId, qty);
    if (result.success)
        std::cout << "\n  [OK] " << result.message << "\n";
    else
        std::cout << "\n  [ERR] " << result.message << "\n";

    pausePrompt();
}

void OrderView::approveRejectFlow() {
    while (true) {
        clearScreen();
        printTitle("   주문 승인 / 거절   ");

        auto reserved = orderCtrl.getReservedOrders();
        std::cout << "  [접수 대기 주문 목록]\n";
        printOrderTable(reserved);

        if (reserved.empty()) { pausePrompt(); break; }

        printLine('-');
        std::string orderNum = readLine("  처리할 주문번호 (0=뒤로가기) : ");
        if (orderNum == "0" || orderNum.empty()) break;

        std::cout << "  [1] 승인   [2] 거절   [0] 취소\n";
        std::string action = readLine("  선택 > ");

        if (action == "1") {
            auto r = orderCtrl.approveOrder(orderNum);
            std::cout << (r.success ? "\n  [OK] " : "\n  [ERR] ") << r.message << "\n";
            pausePrompt();
        } else if (action == "2") {
            auto r = orderCtrl.rejectOrder(orderNum);
            std::cout << (r.success ? "\n  [OK] " : "\n  [ERR] ") << r.message << "\n";
            pausePrompt();
        } else {
            break;
        }
    }
}

void OrderView::run() {
    while (true) {
        clearScreen();
        printTitle("         주문 관리        ");
        std::cout << "\n"
                  << "  [1] 주문 접수 (RESERVED)\n"
                  << "  [2] 주문 승인 / 거절\n"
                  << "  [0] 뒤로가기\n\n";

        std::string choice = readLine("  선택 > ");
        if      (choice == "1") reserveFlow();
        else if (choice == "2") approveRejectFlow();
        else if (choice == "0") break;
        else { std::cout << "  잘못된 선택입니다.\n"; pausePrompt(); }
    }
}

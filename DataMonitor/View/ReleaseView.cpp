#include "ReleaseView.h"
#include "ViewUtils.h"
#include <iostream>
#include <iomanip>

void ReleaseView::run() {
    while (true) {
        clearScreen();
        printTitle("         출고 처리         ");

        auto confirmed = releaseCtrl.getConfirmedOrders();

        std::cout << "\n  [출고 대기 목록 (CONFIRMED)]\n";
        printLine('-');

        if (confirmed.empty()) {
            std::cout << "  (출고 대기 주문이 없습니다)\n";
            pausePrompt();
            break;
        }

        std::cout << std::left
                  << "  " << std::setw(11) << "주문번호"
                  << std::setw(14) << "고객명"
                  << std::setw(9)  << "시료ID"
                  << std::setw(8)  << "수량"
                  << "접수일시\n";
        printLine('-');

        for (const auto& o : confirmed) {
            std::cout << "  " << std::setw(11) << o.orderNumber
                      << std::setw(14) << o.customer
                      << std::setw(9)  << o.sampleId
                      << std::setw(8)  << o.quantity
                      << o.createdAt << "\n";
        }

        printLine('-');
        std::string orderNum = readLine("  출고할 주문번호 (0=뒤로가기) : ");
        if (orderNum == "0" || orderNum.empty()) break;

        auto result = releaseCtrl.releaseOrder(orderNum);
        if (result.success)
            std::cout << "\n  [OK] " << result.message << "\n";
        else
            std::cout << "\n  [ERR] " << result.message << "\n";

        pausePrompt();
    }
}

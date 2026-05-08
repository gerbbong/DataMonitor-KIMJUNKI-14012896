#include "MainView.h"
#include "ViewUtils.h"
#include <iostream>
#include <mutex>

void MainView::display() {
    clearScreen();
    std::lock_guard<std::mutex> lk(dm.mtx);

    printTitle("  반도체 시료 생산 주문 관리 시스템  ");

    std::cout << "  현재 시각 : " << getCurrentTimeStr()   << "\n";
    std::cout << "  등록 시료 : " << dm.samples.size()     << "개\n";
    std::cout << "  총  재고  : " << dm.totalInventory()   << " ea\n";
    std::cout << "  전체 주문 : " << dm.orders.size()      << "건\n";
    std::cout << "  생산 라인 : " << dm.producingCount()   << "건 생산중, "
                                  << dm.waitingCount()     << "건 대기중\n";
    printLine();

    std::cout << "\n"
              << "  [1] 시료 관리\n"
              << "  [2] 주문 (접수 / 승인 / 거절)\n"
              << "  [3] 모니터링\n"
              << "  [4] 출고 처리\n"
              << "  [5] 생산 라인\n"
              << "  [0] 종료\n"
              << "\n";
}

#include "ProductionView.h"
#include "ViewUtils.h"
#include <iostream>
#include <iomanip>
#include <mutex>
#include <sstream>

void ProductionView::run() {
    while (true) {
        clearScreen();
        printTitle("        생산 라인 현황        ");

        {
            std::lock_guard<std::mutex> lk(dm.mtx);

            if (dm.productionQueue.empty()) {
                std::cout << "\n  현재 생산 중인 항목이 없습니다.\n";
            } else {
                // 현재 생산 중
                const auto& cur = dm.productionQueue.front();
                Sample* s = dm.findSample(cur.sampleId);
                Order*  o = dm.findOrder(cur.orderNumber);

                std::cout << "\n  [현재 생산 중]\n";
                printLine('-');
                std::cout << "  주문번호 : " << cur.orderNumber << "\n";
                if (o) std::cout << "  고객명   : " << o->customer << "\n";
                if (s) std::cout << "  시료     : " << s->id << " - " << s->name << "\n";
                std::cout << "  생산계획 : " << cur.quantityToProduce << " ea\n";

                // 진행률 계산 (뮤텍스 내부에서 직접 계산)
                double avgTime   = s ? s->avgProductionTime : 1.0;
                auto   progress  = prod.getProgress(cur, avgTime);

                std::cout << "  진행상황 : "
                          << makeProgressBar(progress.produced, progress.total)
                          << " " << progress.produced << "/" << progress.total << " ea"
                          << " (" << std::fixed << std::setprecision(1)
                          << progress.percent << "%)\n";

                std::ostringstream remStr;
                remStr << std::fixed << std::setprecision(1) << progress.remainingSec;
                std::cout << "  잔여시간 : " << remStr.str() << " 초\n";

                // 대기 중인 항목
                if (dm.productionQueue.size() > 1) {
                    std::cout << "\n  [대기 중인 생산 목록]\n";
                    printLine('-');
                    std::cout << std::left
                              << "  " << std::setw(11) << "주문번호"
                              << std::setw(9)  << "시료ID"
                              << std::setw(10) << "생산수량"
                              << "고객명\n";
                    printLine('-');
                    for (size_t i = 1; i < dm.productionQueue.size(); ++i) {
                        const auto& item = dm.productionQueue[i];
                        Order* wo = dm.findOrder(item.orderNumber);
                        std::cout << "  " << std::setw(11) << item.orderNumber
                                  << std::setw(9)  << item.sampleId
                                  << std::setw(10) << item.quantityToProduce
                                  << (wo ? wo->customer : "-") << "\n";
                    }
                } else {
                    std::cout << "\n  대기 중인 주문이 없습니다.\n";
                }
            }
        }

        printLine();
        std::string input = readLine("  [0] 뒤로가기  [Enter] 새로고침 > ");
        if (input == "0") break;
    }
}

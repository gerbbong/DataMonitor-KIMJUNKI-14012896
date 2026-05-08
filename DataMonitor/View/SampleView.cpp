#include "SampleView.h"
#include "ViewUtils.h"
#include <iostream>
#include <iomanip>

void SampleView::printSampleTable(const std::vector<Sample>& list) {
    if (list.empty()) {
        std::cout << "  (등록된 시료가 없습니다)\n";
        return;
    }
    std::cout << std::left
              << "  " << std::setw(7)  << "시료ID"
              << std::setw(22) << "시료명"
              << std::setw(12) << "생산시간"
              << std::setw(8)  << "수율"
              << std::setw(8)  << "재고\n";
    printLine('-');
    for (const auto& s : list) {
        std::cout << "  " << std::setw(7)  << s.id
                  << std::setw(22) << s.name
                  << std::setw(8)  << s.avgProductionTime << " min/ea"
                  << std::setw(8)  << s.yieldRate
                  << s.inventory << " ea\n";
    }
}

void SampleView::registerFlow() {
    clearScreen();
    printTitle("       시료 등록      ");

    std::string name    = readLine("  시료명        : ");
    std::string timeStr = readLine("  평균 생산시간 (min/ea, 숫자만): ");
    std::string yieldStr= readLine("  수율 (0~1)    : ");

    if (name.empty()) { std::cout << "  취소되었습니다.\n"; pausePrompt(); return; }

    double avgTime  = 0.0, yieldRate = 0.0;
    try { avgTime   = std::stod(timeStr);  } catch (...) { avgTime   = 0; }
    try { yieldRate = std::stod(yieldStr); } catch (...) { yieldRate = 0; }

    auto result = ctrl.registerSample(name, avgTime, yieldRate);
    if (result.success)
        std::cout << "\n  [OK] " << result.sample.id << " / " << result.sample.name << " 등록 완료\n";
    else
        std::cout << "\n  [ERR] " << result.message << "\n";

    pausePrompt();
}

void SampleView::listFlow() {
    clearScreen();
    printTitle("       시료 목록      ");
    auto list = ctrl.getAllSamples();
    printSampleTable(list);
    pausePrompt();
}

void SampleView::searchFlow() {
    clearScreen();
    printTitle("       시료 검색      ");
    std::string query = readLine("  검색어 : ");
    if (query.empty()) return;

    auto list = ctrl.searchSamples(query);
    std::cout << "\n  검색 결과 (" << list.size() << "건):\n";
    printLine('-');
    printSampleTable(list);
    pausePrompt();
}

void SampleView::run() {
    while (true) {
        clearScreen();
        printTitle("       시료 관리      ");
        std::cout << "\n"
                  << "  [1] 시료 등록\n"
                  << "  [2] 시료 조회\n"
                  << "  [3] 시료 검색\n"
                  << "  [0] 뒤로가기\n\n";

        std::string choice = readLine("  선택 > ");
        if      (choice == "1") registerFlow();
        else if (choice == "2") listFlow();
        else if (choice == "3") searchFlow();
        else if (choice == "0") break;
        else { std::cout << "  잘못된 선택입니다.\n"; pausePrompt(); }
    }
}

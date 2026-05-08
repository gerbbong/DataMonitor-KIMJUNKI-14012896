#include <iostream>
#include <string>
#include <filesystem>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include "Controller/DataManager.h"
#include "Controller/SampleController.h"
#include "Controller/OrderController.h"
#include "Controller/ProductionController.h"
#include "Controller/ReleaseController.h"
#include "View/MainView.h"
#include "View/SampleView.h"
#include "View/OrderView.h"
#include "View/MonitoringView.h"
#include "View/ProductionView.h"
#include "View/ReleaseView.h"
#include "View/ViewUtils.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // exe 실행 위치와 같은 폴더에 data.json 저장
    std::string dataPath = "data.json";

    // 컨트롤러 초기화
    DataManager         dm(dataPath);
    SampleController    sampleCtrl(dm);
    OrderController     orderCtrl(dm);
    ProductionController prodCtrl(dm);
    ReleaseController   releaseCtrl(dm);

    // 뷰 초기화
    MainView       mainView(dm, prodCtrl);
    SampleView     sampleView(dm, sampleCtrl);
    OrderView      orderView(dm, orderCtrl, sampleCtrl);
    MonitoringView monitorView(dm);
    ProductionView prodView(dm, prodCtrl);
    ReleaseView    releaseView(dm, releaseCtrl, sampleCtrl);

    // 생산 라인 백그라운드 스레드 시작
    prodCtrl.start();

    // 메인 메뉴 루프
    while (true) {
        mainView.display();
        std::string choice = readLine("  메뉴 선택 > ");

        if      (choice == "1") sampleView.run();
        else if (choice == "2") orderView.run();
        else if (choice == "3") monitorView.run();
        else if (choice == "4") releaseView.run();
        else if (choice == "5") prodView.run();
        else if (choice == "0") {
            prodCtrl.stop();
            std::cout << "\n  시스템을 종료합니다.\n";
            break;
        } else {
            std::cout << "  잘못된 선택입니다.\n";
            pausePrompt();
        }
    }

    return 0;
}

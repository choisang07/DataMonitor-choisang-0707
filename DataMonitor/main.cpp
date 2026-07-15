#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Data/MonitorDataStore.h"
#include "Data/TimeUtil.h"
#include "Model/Order.h"
#include "Monitor/InventoryMonitor.h"
#include "Monitor/OrderMonitor.h"
#include "Monitor/ProductionMonitor.h"
#include "View/ConsoleView.h"

namespace {

void showOrderStatus(MonitorDataStore& store, const ConsoleView& view) {
    store.reload();
    auto counts = OrderMonitor::countByStatus(store.orders());
    view.printOrderSummary(counts);

    for (auto status : OrderMonitor::monitoredStatuses()) {
        std::cout << "\n[" << toString(status) << "]\n";
        view.printOrderList(OrderMonitor::ordersByStatus(store.orders(), status));
    }
}

void showInventory(MonitorDataStore& store, const ConsoleView& view) {
    store.reload();
    auto statuses = InventoryMonitor::evaluate(store.samples(), store.orders());
    view.printInventory(statuses);
}

void showProductionLine(MonitorDataStore& store, const ConsoleView& view) {
    store.reload();
    auto progress = ProductionMonitor::evaluate(store.productionQueue(), store.samples());
    view.printProductionLine(progress);
}

// 통합 실시간 모니터링: 일정 주기로 파일을 다시 읽어(reload) 최신 상태를 반영한다.
// 데이터 파일이 외부(예: Dummy 데이터 생성 Tool, 본 프로젝트)에 의해 변경되거나,
// 생산 진행 중 항목의 경과 시간(wall-clock)이 흘러가는 것을 그 자리에서 확인할 수 있다.
void runWatchMode(MonitorDataStore& store, const ConsoleView& view) {
    int refreshCount = 0;
    while (true) {
        store.reload();
        view.clearScreen();
        ++refreshCount;
        view.printWatchHeader(TimeUtil::nowToString(), refreshCount);

        auto counts = OrderMonitor::countByStatus(store.orders());
        view.printOrderSummary(counts);

        auto inventory = InventoryMonitor::evaluate(store.samples(), store.orders());
        view.printInventory(inventory);

        auto progress = ProductionMonitor::evaluate(store.productionQueue(), store.samples());
        view.printProductionLine(progress);

        std::cout << "\n(q + Enter: 종료, Enter: 새로고침) > ";
        std::string input;
        if (!std::getline(std::cin, input)) {
            break;
        }
        if (input == "q" || input == "Q") {
            break;
        }
    }
}

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // 실행 파일과 같은 경로의 monitor_data.json을 모니터링 대상으로 삼는다.
    MonitorDataStore store("monitor_data.json");
    ConsoleView view;

    if (store.samples().empty() && store.orders().empty()) {
        view.printMessage(
            "[경고] monitor_data.json을 찾을 수 없거나 비어 있습니다. "
            "실행 파일과 같은 폴더에 monitor_data.json이 있는지 확인하세요.");
    }

    bool running = true;
    while (running) {
        view.printMainMenu();
        std::string command = view.promptCommand();

        if (!std::cin) {
            // 표준 입력이 닫힌 경우(EOF) 무한 루프에 빠지지 않도록 종료한다.
            break;
        }

        if (command == "1") {
            showOrderStatus(store, view);
        } else if (command == "2") {
            showInventory(store, view);
        } else if (command == "3") {
            showProductionLine(store, view);
        } else if (command == "4") {
            runWatchMode(store, view);
        } else if (command == "0") {
            running = false;
        } else {
            view.printMessage("알 수 없는 명령입니다.");
        }
    }

    return 0;
}

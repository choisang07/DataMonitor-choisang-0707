#include "ConsoleView.h"

#include <cstdio>
#include <iomanip>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

void ConsoleView::clearScreen() const {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void ConsoleView::printMainMenu() const {
    std::cout << "\n=========================================\n";
    std::cout << " SampleOrderSystem PoC - 데이터 모니터링 Tool\n";
    std::cout << "=========================================\n";
    std::cout << " [1] 주문 상태별 현황 (주문량 확인)\n";
    std::cout << " [2] 시료 재고 현황 (재고량 확인)\n";
    std::cout << " [3] 생산 라인 현황 (생산 중 + 대기 큐)\n";
    std::cout << " [4] 통합 실시간 모니터링 (자동 새로고침, q로 종료)\n";
    std::cout << " [0] 종료\n";
    std::cout << "-----------------------------------------\n";
}

std::string ConsoleView::promptCommand() const {
    std::cout << "명령 선택 > ";
    std::string command;
    std::getline(std::cin, command);
    return command;
}

void ConsoleView::printMessage(const std::string& message) const {
    std::cout << message << "\n";
}

void ConsoleView::printOrderSummary(const std::map<OrderStatus, int>& counts) const {
    std::cout << "\n[주문 상태별 건수] (REJECTED는 모니터링 제외)\n";
    int total = 0;
    for (const auto& [status, count] : counts) {
        std::cout << "  - " << std::left << std::setw(10) << toString(status) << ": " << count << "건\n";
        total += count;
    }
    std::cout << "  합계: " << total << "건\n";
}

void ConsoleView::printOrderList(const std::vector<Order>& orders) const {
    if (orders.empty()) {
        std::cout << "  (해당 상태의 주문 없음)\n";
        return;
    }
    std::cout << "  " << std::left
               << std::setw(8) << "주문ID"
               << std::setw(10) << "시료ID"
               << std::setw(14) << "고객명"
               << std::setw(8) << "수량"
               << std::setw(20) << "등록시각" << "\n";
    for (const auto& order : orders) {
        std::cout << "  " << std::left
                   << std::setw(8) << order.id
                   << std::setw(10) << order.sampleId
                   << std::setw(14) << order.customerName
                   << std::setw(8) << order.quantity
                   << std::setw(20) << order.createdAt << "\n";
    }
}

void ConsoleView::printInventory(const std::vector<InventoryMonitor::InventoryStatus>& statuses) const {
    std::cout << "\n[시료별 재고 현황]\n";
    std::cout << "  " << std::left
               << std::setw(10) << "시료ID"
               << std::setw(14) << "이름"
               << std::setw(8) << "재고"
               << std::setw(12) << "대기수요"
               << "상태" << "\n";
    for (const auto& status : statuses) {
        std::cout << "  " << std::left
                   << std::setw(10) << status.sampleId
                   << std::setw(14) << status.sampleName
                   << std::setw(8) << status.stock
                   << std::setw(12) << status.pendingDemand
                   << InventoryMonitor::toDisplayString(status.level) << "\n";
    }
}

void ConsoleView::printProductionLine(
    const std::vector<ProductionMonitor::ProductionProgress>& progress) const {
    std::cout << "\n[생산 라인 현황] (FIFO)\n";

    if (progress.empty()) {
        std::cout << "  생산 중/대기 중인 항목이 없습니다.\n";
        return;
    }

    bool hasInProgress = false;
    for (const auto& p : progress) {
        if (p.inProgress) {
            hasInProgress = true;
            std::cout << "  [생산 중] 주문 " << p.orderId << " / 시료 " << p.sampleName
                       << " (" << p.sampleId << ")\n";
            std::cout << "    실 생산량: " << p.requiredQuantity << "개, 총 소요시간: "
                       << std::fixed << std::setprecision(1) << p.totalProductionMinutes << "분\n";
            std::cout << "    경과: " << std::fixed << std::setprecision(1) << p.elapsedMinutes
                       << "분 / 진행률: " << std::setprecision(1) << p.progressPercent << "%\n";
        }
    }
    if (!hasInProgress) {
        std::cout << "  현재 생산 중인 항목이 없습니다.\n";
    }

    std::cout << "  대기 큐:\n";
    bool hasWaiting = false;
    for (size_t i = 0; i < progress.size(); ++i) {
        if (progress[i].inProgress) continue;
        hasWaiting = true;
        const auto& p = progress[i];
        std::cout << "    " << i << ". 주문 " << p.orderId << " / 시료 " << p.sampleName
                   << " - 실 생산량 " << p.requiredQuantity << "개, 예상 소요 "
                   << std::fixed << std::setprecision(1) << p.totalProductionMinutes << "분\n";
    }
    if (!hasWaiting) {
        std::cout << "    (대기 중인 항목 없음)\n";
    }
}

void ConsoleView::printWatchHeader(const std::string& timestamp, int refreshCount) const {
    std::cout << "=========================================\n";
    std::cout << " 실시간 모니터링 (새로고침 #" << refreshCount << " / " << timestamp << ")\n";
    std::cout << " 'q' + Enter 로 종료, 그 외 Enter로 즉시 새로고침\n";
    std::cout << "=========================================\n";
}

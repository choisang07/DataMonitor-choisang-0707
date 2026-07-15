#pragma once

#include <map>
#include <string>
#include <vector>

#include "../Model/Order.h"
#include "../Monitor/InventoryMonitor.h"
#include "../Monitor/ProductionMonitor.h"

// 콘솔 출력만 담당한다 (ConsoleMVC PoC의 View 계층 역할 분리 원칙을 그대로 따름).
// 비즈니스 로직(집계/판정)은 Monitor 네임스페이스가 담당하고, 여기서는 그 결과만 그린다.
class ConsoleView {
public:
    void clearScreen() const;
    void printMainMenu() const;
    std::string promptCommand() const;
    void printMessage(const std::string& message) const;

    void printOrderSummary(const std::map<OrderStatus, int>& counts) const;
    void printOrderList(const std::vector<Order>& orders) const;

    void printInventory(const std::vector<InventoryMonitor::InventoryStatus>& statuses) const;

    void printProductionLine(const std::vector<ProductionMonitor::ProductionProgress>& progress) const;

    void printWatchHeader(const std::string& timestamp, int refreshCount) const;
};

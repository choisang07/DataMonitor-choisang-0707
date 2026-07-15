#pragma once

#include <string>
#include <vector>

#include "../Model/Order.h"
#include "../Model/Sample.h"

// "재고량 확인" (requirement.md 5.5) 도메인 로직.
namespace InventoryMonitor {

enum class StockLevel {
    SUFFICIENT, // 여유: 재고 >= 대기 수요
    SHORTAGE,   // 부족: 0 < 재고 < 대기 수요
    DEPLETED    // 고갈: 재고 == 0
};

std::string toDisplayString(StockLevel level);

struct InventoryStatus {
    std::string sampleId;
    std::string sampleName;
    int stock = 0;
    int pendingDemand = 0; // RESERVED 상태(아직 재고 미차감) 주문 수량 합
    StockLevel level = StockLevel::SUFFICIENT;
};

// 시료별 재고 상태를 계산한다.
// pendingDemand는 RESERVED 상태 주문의 수량 합으로 정의한다.
// (CONFIRMED/PRODUCING은 승인 시점에 이미 재고 차감/생산 큐 반영이 끝난 주문이므로
//  "현재 재고 대비 신규 수요"의 기준으로는 RESERVED만 사용한다. README 참고.)
std::vector<InventoryStatus> evaluate(const std::vector<Sample>& samples,
                                       const std::vector<Order>& orders);

} // namespace InventoryMonitor

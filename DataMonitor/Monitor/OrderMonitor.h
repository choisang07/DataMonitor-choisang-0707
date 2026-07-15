#pragma once

#include <map>
#include <vector>

#include "../Model/Order.h"

// "주문량 확인" (requirement.md 5.5) 도메인 로직.
// REJECTED는 모니터링 대상에서 제외한다.
namespace OrderMonitor {

// 모니터링 대상 상태 목록(REJECTED 제외), 표시 순서 고정.
const std::vector<OrderStatus>& monitoredStatuses();

// 상태별 주문 건수 집계 (REJECTED 제외).
std::map<OrderStatus, int> countByStatus(const std::vector<Order>& orders);

// 특정 상태의 주문 목록만 추출.
std::vector<Order> ordersByStatus(const std::vector<Order>& orders, OrderStatus status);

} // namespace OrderMonitor

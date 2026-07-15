#include "OrderMonitor.h"

#include <algorithm>

namespace OrderMonitor {

const std::vector<OrderStatus>& monitoredStatuses() {
    static const std::vector<OrderStatus> statuses = {
        OrderStatus::RESERVED,
        OrderStatus::PRODUCING,
        OrderStatus::CONFIRMED,
        OrderStatus::RELEASE
    };
    return statuses;
}

std::map<OrderStatus, int> countByStatus(const std::vector<Order>& orders) {
    std::map<OrderStatus, int> counts;
    for (auto status : monitoredStatuses()) {
        counts[status] = 0;
    }
    for (const auto& order : orders) {
        if (order.status == OrderStatus::REJECTED) {
            continue; // 5.5절: REJECTED는 모니터링 제외
        }
        counts[order.status]++;
    }
    return counts;
}

std::vector<Order> ordersByStatus(const std::vector<Order>& orders, OrderStatus status) {
    std::vector<Order> result;
    std::copy_if(orders.begin(), orders.end(), std::back_inserter(result),
                 [status](const Order& o) { return o.status == status; });
    return result;
}

} // namespace OrderMonitor

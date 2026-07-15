#include "InventoryMonitor.h"

namespace InventoryMonitor {

std::string toDisplayString(StockLevel level) {
    switch (level) {
        case StockLevel::SUFFICIENT: return "여유";
        case StockLevel::SHORTAGE:   return "부족";
        case StockLevel::DEPLETED:   return "고갈";
    }
    return "알수없음";
}

std::vector<InventoryStatus> evaluate(const std::vector<Sample>& samples,
                                       const std::vector<Order>& orders) {
    std::vector<InventoryStatus> result;
    result.reserve(samples.size());

    for (const auto& sample : samples) {
        InventoryStatus status;
        status.sampleId = sample.id;
        status.sampleName = sample.name;
        status.stock = sample.stock;

        int demand = 0;
        for (const auto& order : orders) {
            if (order.sampleId == sample.id && order.status == OrderStatus::RESERVED) {
                demand += order.quantity;
            }
        }
        status.pendingDemand = demand;

        if (status.stock == 0) {
            status.level = StockLevel::DEPLETED;
        } else if (status.stock < status.pendingDemand) {
            status.level = StockLevel::SHORTAGE;
        } else {
            status.level = StockLevel::SUFFICIENT;
        }

        result.push_back(status);
    }

    return result;
}

} // namespace InventoryMonitor

#pragma once

#include <string>
#include <vector>

#include "../Model/ProductionQueueEntry.h"
#include "../Model/Sample.h"

// "생산 라인" (requirement.md 5.6) 도메인 로직.
// 생산 라인은 하나이며, 큐(FIFO)의 맨 앞 항목만 실제로 생산 중이고 나머지는 대기한다.
namespace ProductionMonitor {

struct ProductionProgress {
    std::string orderId;
    std::string sampleId;
    std::string sampleName;
    int requiredQuantity = 0;
    double totalProductionMinutes = 0.0;
    double elapsedMinutes = 0.0;   // wall-clock 기준 경과 시간 (대기 중이면 0)
    double progressPercent = 0.0;  // 0~100 (대기 중이면 0)
    bool inProgress = false;       // true: 현재 생산 중(큐의 head), false: 대기 중
};

// productionQueue는 FIFO 순서로 저장되어 있다고 가정한다 (queue[0]이 가장 먼저 들어온 항목).
std::vector<ProductionProgress> evaluate(const std::vector<ProductionQueueEntry>& queue,
                                          const std::vector<Sample>& samples);

} // namespace ProductionMonitor

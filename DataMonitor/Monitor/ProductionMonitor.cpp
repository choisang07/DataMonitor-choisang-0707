#include "ProductionMonitor.h"

#include <algorithm>

#include "../Data/TimeUtil.h"

namespace ProductionMonitor {

namespace {

std::string sampleNameOf(const std::vector<Sample>& samples, const std::string& sampleId) {
    auto it = std::find_if(samples.begin(), samples.end(),
                            [&sampleId](const Sample& s) { return s.id == sampleId; });
    return it != samples.end() ? it->name : sampleId;
}

} // namespace

std::vector<ProductionProgress> evaluate(const std::vector<ProductionQueueEntry>& queue,
                                          const std::vector<Sample>& samples) {
    std::vector<ProductionProgress> result;
    result.reserve(queue.size());

    for (size_t i = 0; i < queue.size(); ++i) {
        const auto& entry = queue[i];
        ProductionProgress progress;
        progress.orderId = entry.orderId;
        progress.sampleId = entry.sampleId;
        progress.sampleName = sampleNameOf(samples, entry.sampleId);
        progress.requiredQuantity = entry.requiredQuantity;
        progress.totalProductionMinutes = entry.totalProductionMinutes;

        // 큐의 맨 앞(i == 0)이면서 startedAt이 기록된 항목만 "생산 중"이다.
        progress.inProgress = (i == 0 && !entry.startedAt.empty());

        if (progress.inProgress) {
            double elapsed = TimeUtil::elapsedMinutes(entry.startedAt);
            progress.elapsedMinutes = elapsed;
            if (entry.totalProductionMinutes > 0) {
                double percent = (elapsed / entry.totalProductionMinutes) * 100.0;
                progress.progressPercent = percent > 100.0 ? 100.0 : percent;
            }
        }

        result.push_back(progress);
    }

    return result;
}

} // namespace ProductionMonitor

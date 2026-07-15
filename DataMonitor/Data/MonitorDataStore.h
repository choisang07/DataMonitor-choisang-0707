#pragma once

#include <string>
#include <vector>

#include "../Model/Order.h"
#include "../Model/ProductionQueueEntry.h"
#include "../Model/Sample.h"

// 모니터링 대상 JSON 파일(monitor_data.json)을 읽어 메모리로 올리는 순수 I/O 계층.
// 이 도구는 "조회 전용" 관리자 도구이므로 저장(save) 기능은 제공하지 않는다.
// 실시간성은 매 조회/새로고침 시 파일을 다시 읽어들이는 방식(폴링)으로 구현한다.
class MonitorDataStore {
public:
    explicit MonitorDataStore(std::string filePath);

    // 파일을 다시 읽어 최신 상태로 갱신한다. 실패 시 false를 반환하고 기존 데이터는 유지한다.
    bool reload();

    const std::vector<Sample>& samples() const { return samples_; }
    const std::vector<Order>& orders() const { return orders_; }
    const std::vector<ProductionQueueEntry>& productionQueue() const { return productionQueue_; }

    // 파일의 마지막 수정 시각(초 단위 타임스탬프). 파일이 없으면 0.
    long long lastWriteTime() const;

    const std::string& filePath() const { return filePath_; }

private:
    std::string filePath_;
    std::vector<Sample> samples_;
    std::vector<Order> orders_;
    std::vector<ProductionQueueEntry> productionQueue_;
};

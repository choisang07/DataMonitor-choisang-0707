#include "MonitorDataStore.h"

#include <fstream>
#include <sys/stat.h>

#include "../vendor/nlohmann/json.hpp"

MonitorDataStore::MonitorDataStore(std::string filePath) : filePath_(std::move(filePath)) {
    reload();
}

bool MonitorDataStore::reload() {
    std::ifstream in(filePath_);
    if (!in.is_open()) {
        return false;
    }

    nlohmann::json j;
    try {
        in >> j;
    } catch (const std::exception&) {
        return false;
    }

    try {
        samples_ = j.value("samples", std::vector<Sample>{});
        orders_ = j.value("orders", std::vector<Order>{});
        productionQueue_ = j.value("productionQueue", std::vector<ProductionQueueEntry>{});
    } catch (const std::exception&) {
        return false;
    }

    return true;
}

long long MonitorDataStore::lastWriteTime() const {
    struct stat result{};
    if (stat(filePath_.c_str(), &result) == 0) {
        return static_cast<long long>(result.st_mtime);
    }
    return 0;
}

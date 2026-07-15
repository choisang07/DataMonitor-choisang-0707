#pragma once

#include <ctime>
#include <sstream>
#include <string>

// "YYYY-MM-DD HH:MM:SS" 포맷의 wall-clock 시각 문자열 <-> time_t 변환 유틸.
// 생산 큐의 startedAt 기록/경과 시간 계산에 사용한다 (requirement.md 5.6 규칙 3).
namespace TimeUtil {

inline std::string nowToString() {
    std::time_t t = std::time(nullptr);
    std::tm tmBuf{};
    localtime_s(&tmBuf, &t);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmBuf);
    return buf;
}

inline std::time_t parse(const std::string& text) {
    if (text.empty()) {
        return 0;
    }
    std::tm tmBuf{};
    std::istringstream ss(text);
    ss >> std::get_time(&tmBuf, "%Y-%m-%d %H:%M:%S");
    if (ss.fail()) {
        return 0;
    }
    return std::mktime(&tmBuf);
}

// 두 시각(문자열) 사이의 경과 시간(분)을 반환한다. 유효하지 않으면 0.
inline double elapsedMinutes(const std::string& startedAt) {
    if (startedAt.empty()) {
        return 0.0;
    }
    std::time_t start = parse(startedAt);
    if (start == 0) {
        return 0.0;
    }
    std::time_t now = std::time(nullptr);
    double seconds = std::difftime(now, start);
    if (seconds < 0) {
        seconds = 0;
    }
    return seconds / 60.0;
}

} // namespace TimeUtil

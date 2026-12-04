#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include "firmware/WifiProbe/Detector.h"

bool parseTime(const std::string& field, uint32_t& value) {
    value = 0;
    if (field.empty()) return false;
    for (char digit : field) {
        if (digit < '0' || digit > '9') return false;
        const unsigned part = digit - '0';
        if (value > (std::numeric_limits<uint32_t>::max() - part) / 10) return false;
        value = value * 10 + part;
    }
    return true;
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: replay <trace.csv>\n";
        return 1;
    }
    std::ifstream trace(argv[1]);
    if (!trace) {
        std::cerr << "Cannot open " << argv[1] << '\n';
        return 1;
    }
    Detector detector;
    std::string line;
    uint32_t previous = 0;
    unsigned lineNumber = 0;
    while (std::getline(trace, line)) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (lineNumber == 1 && line == "ms,state") continue;
        const auto comma = line.find(',');
        const auto state = comma == std::string::npos ? "" : line.substr(comma + 1);
        uint32_t now;
        if (lineNumber == 1 || !parseTime(line.substr(0, comma), now)
            || (lineNumber > 2 && now <= previous) || (state != "up" && state != "down")) {
            std::cerr << "Invalid trace at line " << lineNumber << '\n';
            return 1;
        }
        previous = now;
        const auto observation = detector.sample(now, state == "up");
        if (observation.event) std::cout << now << ',' << observation.event << '\n';
        if (observation.alert) std::cout << now << ",ALERT_DISCONNECT_BURST\n";
    }
    if (trace.bad() || lineNumber < 2) {
        std::cerr << "Incomplete trace\n";
        return 1;
    }
    return 0;
}

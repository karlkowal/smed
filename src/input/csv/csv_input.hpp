#pragma once

#include <vector>
#include <string>
#include <cstdint>

struct Trade {
    std::int64_t timestamp_ms;
    double price;
    int volume;
};

std::vector<Trade> getMarketData(const std::string& inputString);
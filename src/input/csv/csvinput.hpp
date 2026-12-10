#pragma once

#include <optional>
#include <vector>
#include <string>
#include <cstdint>

struct Trade {
    std::int64_t timestamp_ms;
    double price;
    int volume;
};

std::optional<std::vector<Trade>> getMarketData(const std::string& inputString);
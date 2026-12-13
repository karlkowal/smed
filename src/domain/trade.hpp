#pragma once

#include <cstdint>

struct Trade {
    std::int64_t timestamp_ms;
    double price;
    int volume;
};
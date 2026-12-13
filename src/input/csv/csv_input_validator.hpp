#pragma once
#include "domain/trade.hpp"

#include <expected>
#include <string>

namespace csv_validator {
std::expected<Trade, std::string> parse_trade(const std::string& row, std::size_t line_number, std::int64_t timestamp);
}
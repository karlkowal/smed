#pragma once

#include "domain/trade.hpp"

#include <vector>
#include <string>
#include <expected>

std::expected<std::vector<Trade>, std::string> getMarketData(const std::string& inputString);
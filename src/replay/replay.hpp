#pragma once

#include "domain/trade.hpp"

#include <vector>
#include <functional>

using TradeCallback = std::function<void(const Trade&)>;
void replay(const std::vector<Trade>& trades, const TradeCallback& on_trade);
#include "domain/trade.hpp"
#include "replay.hpp"

#include <vector>

void replay(const std::vector<Trade>& trades, const TradeCallback& on_trade){
    for(const Trade& trade : trades){
        on_trade(trade);
    }
}
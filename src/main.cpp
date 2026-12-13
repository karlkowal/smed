#include "input/csv/csv_input.hpp"
#include "replay/replay.hpp"

#include <iostream>

void print_trade(const Trade& trade) {
    std::cout << trade.price << '\n';
}

int main()
{
    const auto marketData {getMarketData("test/fixtures/valid/trades.csv")};
    //Here we will load the config for the buy strategy
    if(marketData) replay(marketData.value(), print_trade);
    return 0;
}
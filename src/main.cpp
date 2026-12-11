#include "input/csv/csv_input.hpp"

int main()
{
    const auto marketData {getMarketData("test/fixtures/trades.csv")};
    return 0;
}
#include "input/csv/csv_input.hpp"

int main()
{
    const auto marketData {getMarketData("test/fixtures/valid/trades.csv")};
    return 0;
}
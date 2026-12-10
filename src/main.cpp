#include "input/csv/csvinput.hpp"

int main()
{
    const auto marketData {getMarketData("test/fixtures/trades.csv")};
    return 0;
}
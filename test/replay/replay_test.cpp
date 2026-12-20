#include "replay.hpp"

#include <gtest/gtest.h>
#include <vector>

TEST(ReplayInput, EmptyInput)
{
    const std::vector<Trade> trades;
    std::size_t count{0};

    auto callback = [&count](const Trade&) {
        ++count;
    };

    replay(trades, callback);

    EXPECT_EQ(count, 0u);
}

TEST(ReplayInput, PreservesTradeOrder)
{
    const std::vector<Trade> trades{
        {1000, 100.25, 10},
        {1250, 100.30, 5},
        {1250, 100.20, 8}
    };

    std::vector<Trade> received;

    auto callback = [&received](const Trade& trade) {
        received.push_back(trade);
    };

    replay(trades, callback);

    ASSERT_EQ(received.size(), trades.size());

    for (std::size_t i = 0; i < trades.size(); ++i) {
        EXPECT_EQ(received[i].timestamp_ms, trades[i].timestamp_ms);
        EXPECT_EQ(received[i].price, trades[i].price);
        EXPECT_EQ(received[i].volume, trades[i].volume);
    }
}
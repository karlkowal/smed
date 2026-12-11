#include "csv_input.hpp"

#include <gtest/gtest.h>

//CsvInput is the name of the group and the test ReadsFiveTrades
TEST(CsvInput, ReadsFiveTrades)
{
    const auto trades = getMarketData("fixtures/trades.csv");

    //Considering the trades is a option we check for value.
    ASSERT_TRUE(trades.has_value());
    //Checks for correct length
    EXPECT_EQ(trades->size(), 5u);
}

TEST(CsvInput, ReturnsNoValueFromMissingFile)
{
    const auto trades = getMarketData("This is a invalid path");
    ASSERT_FALSE(trades.has_value());
}


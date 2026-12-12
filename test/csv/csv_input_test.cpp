#include "csv_input.hpp"

#include <gtest/gtest.h>

//CsvInput is the name of the group and the test ReadsFiveTrades
TEST(CsvInput, ReadsFiveTrades)
{
    const auto trades {getMarketData("fixtures/valid/trades.csv")};

    EXPECT_EQ(trades.size(), 5u);
}

TEST(CsvInput, ThrowsForMissingFile)
{
    try {
        getMarketData("Invalid path to file");
        FAIL() << "Expected std::runtime_error";
    }
    catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Could not read file at: Invalid path to file");
    }
}

TEST(CsvInput, ThrowsForInvalidPrice)
{
    try {
        getMarketData("fixtures/invalid/invalid_price.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Invalid price on line 3");
    }
}

TEST(CsvInput, ThrowsForInvalidVolume)
{
    try {
        getMarketData("fixtures/invalid/invalid_volume.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Invalid volume on line 3");
    }
}

TEST(CsvInput, ThrowsForInvalidTimestamp)
{
    try {
        getMarketData("fixtures/invalid/invalid_timestamp.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Invalid timestamp on line 3");
    }
}

TEST(CsvInput, ThrowsForOutOfRangePrice)
{
    try {
        getMarketData("fixtures/out_of_range/price_out_of_range.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Price out of range on line 3");
    }
}

TEST(CsvInput, ThrowsForOutOfRangeVolume)
{
    try {
        getMarketData("fixtures/out_of_range/volume_out_of_range.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Volume out of range on line 3");
    }
}

TEST(CsvInput, ThrowsForOutOfRangeTimestamp)
{
    try {
        getMarketData("fixtures/out_of_range/timestamp_out_of_range.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Timestamp out of range on line 3");
    }
}

TEST(CsvInput, ThrowsForTrailingCharactersOnPrice)
{
    try {
        getMarketData("fixtures/trailing_characters/price.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Invalid price on line 3");
    }
}

TEST(CsvInput, ThrowsForTrailingCharactersOnVolume)
{
    try {
        getMarketData("fixtures/trailing_characters/volume.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Invalid volume on line 3");
    }
}

TEST(CsvInput, ThrowsForTrailingCharactersOnTimestamp)
{
    try {
        getMarketData("fixtures/trailing_characters/timestamp.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Invalid timestamp on line 3");
    }
}

TEST(CsvInput, ThrowsForInvalidCsvHeader)
{
    try {
        getMarketData("fixtures/invalid/invalid_header.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Invalid CSV header");
    }
}

TEST(CsvInput, ThrowsForNegativeVolume)
{
    try {
        getMarketData("fixtures/invalid/negative_volume.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Volume is negative or zero on line 3");
    }
}

TEST(CsvInput, ThrowsForZeroVolume)
{
    try {
        getMarketData("fixtures/invalid/zero_volume.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Volume is negative or zero on line 3");
    }
}

TEST(CsvInput, ThrowsForNegativePrice)
{
    try {
        getMarketData("fixtures/invalid/negative_price.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Price is negative or zero on line 3");
    }
}

TEST(CsvInput, ThrowsForZeroPrice)
{
    try {
        getMarketData("fixtures/invalid/zero_price.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Price is negative or zero on line 3");
    }
}

TEST(CsvInput, ThrowsForTimestampOutOfOrder)
{
    try {
        getMarketData("fixtures/invalid/timestamp_out_of_order.csv");
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& error) {
        EXPECT_STREQ(error.what(), "Timestamp out of order on line 3");
    }
}
#include "csv_input.hpp"

#include <string>

#include <gtest/gtest.h>

namespace {
void expect_csv_error(const std::string& file_path, const std::string& expected_error) {
    const auto result = getMarketData(file_path);
    ASSERT_FALSE(result.has_value()) << file_path;
    EXPECT_EQ(expected_error, result.error()) << file_path;
}
} 

//CsvInput is the name of the group and the test ReadsFiveTrades
TEST(CsvInput, ReadsFiveTrades)
{
    const auto trades {getMarketData("fixtures/valid/trades.csv")};

    ASSERT_TRUE(trades.has_value()) << trades.error();
    EXPECT_EQ(trades->size(), 5u);
}

TEST(CsvInput, ReturnsErrorForMissingFile)
{
    expect_csv_error(
        "Invalid path to file",
        "Could not read file at: Invalid path to file"
    );
}

TEST(CsvInput, ReturnsErrorForInvalidPrice)
{
    expect_csv_error(
        "fixtures/invalid/invalid_price.csv",
        "Invalid price on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForInvalidVolume)
{
    expect_csv_error(
        "fixtures/invalid/invalid_volume.csv",
        "Invalid volume on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForInvalidTimestamp)
{
    expect_csv_error(
        "fixtures/invalid/invalid_timestamp.csv",
        "Invalid timestamp on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForOutOfRangePrice)
{
    expect_csv_error(
        "fixtures/out_of_range/price_out_of_range.csv",
        "Price out of range on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForOutOfRangeVolume)
{
    expect_csv_error(
        "fixtures/out_of_range/volume_out_of_range.csv",
        "Volume out of range on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForOutOfRangeTimestamp)
{
    expect_csv_error(
        "fixtures/out_of_range/timestamp_out_of_range.csv",
        "Timestamp out of range on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForTrailingCharactersOnPrice)
{
    expect_csv_error(
        "fixtures/trailing_characters/price.csv",
        "Invalid price on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForTrailingCharactersOnVolume)
{
    expect_csv_error(
        "fixtures/trailing_characters/volume.csv",
        "Invalid volume on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForTrailingCharactersOnTimestamp)
{
    expect_csv_error(
        "fixtures/trailing_characters/timestamp.csv",
        "Invalid timestamp on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForInvalidCsvHeader)
{
    expect_csv_error(
        "fixtures/invalid/invalid_header.csv",
        "Invalid CSV header"
    );
}

TEST(CsvInput, ReturnsErrorForNegativeVolume)
{
    expect_csv_error(
        "fixtures/invalid/negative_volume.csv",
        "Volume is negative or zero on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForZeroVolume)
{
    expect_csv_error(
        "fixtures/invalid/zero_volume.csv",
        "Volume is negative or zero on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForNegativePrice)
{
    expect_csv_error(
        "fixtures/invalid/negative_price.csv",
        "Price is negative or zero on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForZeroPrice)
{
    expect_csv_error(
        "fixtures/invalid/zero_price.csv",
        "Price is negative or zero on line 3"
    );
}

TEST(CsvInput, ReturnsErrorForTimestampOutOfOrder)
{
    expect_csv_error(
        "fixtures/invalid/timestamp_out_of_order.csv",
        "Timestamp out of order on line 3"
    );
}
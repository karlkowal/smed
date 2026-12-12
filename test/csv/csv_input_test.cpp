#include "csv_input.hpp"

#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

namespace {
void expect_csv_error(const std::string& file_path, const std::string& expected_error) {
    try {
        getMarketData(file_path);
        FAIL() << "Expected std::runtime_error for " << file_path;
    } catch (const std::runtime_error& error) {
        EXPECT_EQ(expected_error, error.what()) << file_path;
    }
}
} 

//CsvInput is the name of the group and the test ReadsFiveTrades
TEST(CsvInput, ReadsFiveTrades)
{
    const auto trades {getMarketData("fixtures/valid/trades.csv")};

    EXPECT_EQ(trades.size(), 5u);
}

TEST(CsvInput, ThrowsForMissingFile)
{
    expect_csv_error(
        "Invalid path to file",
        "Could not read file at: Invalid path to file"
    );
}

TEST(CsvInput, ThrowsForInvalidPrice)
{
    expect_csv_error(
        "fixtures/invalid/invalid_price.csv",
        "Invalid price on line 3"
    );
}

TEST(CsvInput, ThrowsForInvalidVolume)
{
    expect_csv_error(
        "fixtures/invalid/invalid_volume.csv",
        "Invalid volume on line 3"
    );
}

TEST(CsvInput, ThrowsForInvalidTimestamp)
{
    expect_csv_error(
        "fixtures/invalid/invalid_timestamp.csv",
        "Invalid timestamp on line 3"
    );
}

TEST(CsvInput, ThrowsForOutOfRangePrice)
{
    expect_csv_error(
        "fixtures/out_of_range/price_out_of_range.csv",
        "Price out of range on line 3"
    );
}

TEST(CsvInput, ThrowsForOutOfRangeVolume)
{
    expect_csv_error(
        "fixtures/out_of_range/volume_out_of_range.csv",
        "Volume out of range on line 3"
    );
}

TEST(CsvInput, ThrowsForOutOfRangeTimestamp)
{
    expect_csv_error(
        "fixtures/out_of_range/timestamp_out_of_range.csv",
        "Timestamp out of range on line 3"
    );
}

TEST(CsvInput, ThrowsForTrailingCharactersOnPrice)
{
    expect_csv_error(
        "fixtures/trailing_characters/price.csv",
        "Invalid price on line 3"
    );
}

TEST(CsvInput, ThrowsForTrailingCharactersOnVolume)
{
    expect_csv_error(
        "fixtures/trailing_characters/volume.csv",
        "Invalid volume on line 3"
    );
}

TEST(CsvInput, ThrowsForTrailingCharactersOnTimestamp)
{
    expect_csv_error(
        "fixtures/trailing_characters/timestamp.csv",
        "Invalid timestamp on line 3"
    );
}

TEST(CsvInput, ThrowsForInvalidCsvHeader)
{
    expect_csv_error(
        "fixtures/invalid/invalid_header.csv",
        "Invalid CSV header"
    );
}

TEST(CsvInput, ThrowsForNegativeVolume)
{
    expect_csv_error(
        "fixtures/invalid/negative_volume.csv",
        "Volume is negative or zero on line 3"
    );
}

TEST(CsvInput, ThrowsForZeroVolume)
{
    expect_csv_error(
        "fixtures/invalid/zero_volume.csv",
        "Volume is negative or zero on line 3"
    );
}

TEST(CsvInput, ThrowsForNegativePrice)
{
    expect_csv_error(
        "fixtures/invalid/negative_price.csv",
        "Price is negative or zero on line 3"
    );
}

TEST(CsvInput, ThrowsForZeroPrice)
{
    expect_csv_error(
        "fixtures/invalid/zero_price.csv",
        "Price is negative or zero on line 3"
    );
}

TEST(CsvInput, ThrowsForTimestampOutOfOrder)
{
    expect_csv_error(
        "fixtures/invalid/timestamp_out_of_order.csv",
        "Timestamp out of order on line 3"
    );
}
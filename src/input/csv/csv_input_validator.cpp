#include "domain/trade.hpp"
#include "csv_input_validator.hpp"

#include <string>
#include <sstream>
#include <expected>
#include <format>
#include <cmath>

namespace {
std::expected<std::int64_t, std::string> parse_timestamp(const std::string& text, std::size_t line_number, std::int64_t timestamp);
std::expected<double, std::string> parse_price(const std::string& text, std::size_t line_number);
std::expected<int, std::string> parse_volume(const std::string& text, std::size_t line_number);
}

namespace csv_validator {
std::expected<Trade, std::string> parse_trade(const std::string& text, std::size_t line_number, std::int64_t previous_timestamp) {
    std::string timestampText, priceText, volumeText;
    std::stringstream string_stream {text};

    std::getline(string_stream, timestampText, ',');
    std::getline(string_stream, priceText, ',');
    std::getline(string_stream, volumeText, ',');


    auto price {parse_price(priceText, line_number)};
    if(!price) return std::unexpected(price.error());

    auto volume {parse_volume(volumeText, line_number)};
    if(!volume) return std::unexpected(volume.error());

    auto timestamp {parse_timestamp(timestampText, line_number, previous_timestamp)};
    if(!timestamp) return std::unexpected(timestamp.error());

    return Trade {timestamp.value(), price.value(), volume.value()};
}
}

namespace {
std::expected<double, std::string> parse_price(const std::string& text, std::size_t line_number){
    try {

        std::size_t pos {};
        auto price {std::stod(text, &pos)};
        if(pos != text.size()) {
            return std::unexpected(
                std::format("Invalid price on line {}", line_number)
            );
        }

        if(price <= 0 || !std::isfinite(price)) {
            return std::unexpected(
                std::format("Price is negative or zero on line {}", line_number)
            );
        }

        return price;

    } catch (const std::invalid_argument&) {
        return std::unexpected(
            std::format("Invalid price on line {}", line_number)
        );
    } catch (const std::out_of_range&) {
        return std::unexpected(
            std::format("Price out of range on line {}", line_number)
        );
    }
}

std::expected<int, std::string> parse_volume(const std::string& text, std::size_t line_number) {
    try{

        std::size_t pos {};
        auto volume {std::stoi(text, &pos)};
        if(pos != text.size()) {
            return std::unexpected(
                std::format("Invalid volume on line {}", line_number)
            );
        }

        if (volume <= 0) {
            return std::unexpected(
                std::format("Volume is negative or zero on line {}", line_number)
            );
        }

        return volume;

    } catch (const std::invalid_argument&) {
        return std::unexpected(
           std::format("Invalid volume on line {}", line_number)
        );
    } catch (const std::out_of_range&) {
        return std::unexpected(
            std::format("Volume out of range on line {}", line_number)
        );
    }
}
    
std::expected<std::int64_t, std::string> parse_timestamp(const std::string& text, std::size_t line_number, std::int64_t previous_timestamp) {
    try {

        /* 
        * Checks if stoll reads the fulls string or stops.
        * Exempel 123a
        * The text size would be 4 and the pos would be 3
        * So we throw error here for "bad parsing" or something.
        */

        std::size_t pos{};
        auto timestamp {std::stoll(text, &pos)};

        if(pos != text.size()) {
            return std::unexpected(
                std::format("Invalid timestamp on line {}", line_number)
            );
        }

        if (previous_timestamp > timestamp) {
            return std::unexpected(
                std::format("Timestamp out of order on line {}", line_number)
            );
        }

        return timestamp;

    } catch (const std::invalid_argument&) {
        return std::unexpected(
            std::format("Invalid timestamp on line {}", line_number)
        );
    } catch (const std::out_of_range&) {
        return std::unexpected(
            std::format("Timestamp out of range on line {}", line_number)
        );
    }
}
}
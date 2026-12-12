#include "csv_input.hpp"

#include <vector>
#include <fstream>
#include <string>
#include <string_view>
#include <sstream>
#include <stdexcept>
#include <cmath>

namespace {
    std::int64_t parse_timestamp(const std::string& text, std::size_t line_number, std::int64_t timestamp);
    double parse_price(const std::string& text, std::size_t line_number);
    int parse_volume(const std::string& text, std::size_t line_number);
}

std::vector<Trade> getMarketData(const std::string& inputString) {
    std::vector<Trade> data{};
    std::ifstream file{inputString};
    std::string row{};

    if(file.is_open()) {
        std::stringstream stringStream;
        std::size_t line_number{1};

        //Header row. 
        std::getline(file,row);

        if (row != "timestamp,price,volume") {
            throw std::runtime_error("Invalid CSV header");
        }

        while(std::getline(file, row)){
            ++line_number;
            stringStream.clear();
            stringStream.str(row);
            std::string timestampText, priceText, volumeText;

            std::getline(stringStream, timestampText, ',');
            std::getline(stringStream, priceText, ',');
            std::getline(stringStream, volumeText, ',');

            std::int64_t previous_timestamp = data.empty() ? 0 : data.back().timestamp_ms;

            Trade trade {
                parse_timestamp(timestampText, line_number, previous_timestamp),
                parse_price(priceText, line_number),
                parse_volume(volumeText, line_number), 
            };

            data.push_back(trade);
        }

    } else {
        throw std::runtime_error("Could not read file at: " + inputString);
    }

    return data; 
}

namespace {
    double parse_price(const std::string& text, std::size_t line_number){
        try {

            std::size_t pos {};
            auto price {std::stod(text, &pos)};
            if(pos != text.size()) {
                throw std::runtime_error(
                    "Invalid price on line " + std::to_string(line_number)
                );
            }

            if(price <= 0 || !std::isfinite(price)) {
                throw std::runtime_error(
                    "Price is negative or zero on line " + std::to_string(line_number)
                );
            }

            return price;

        } catch (const std::invalid_argument&) {
            throw std::runtime_error(
                "Invalid price on line " + std::to_string(line_number)
            );
        } catch (const std::out_of_range&) {
            throw std::runtime_error(
                "Price out of range on line " + std::to_string(line_number)
            );
        }
    }

    int parse_volume(const std::string& text, std::size_t line_number) {
        try{

            std::size_t pos {};
            auto volume {std::stoi(text, &pos)};
            if(pos != text.size()) {
                throw std::runtime_error(
                    "Invalid volume on line " + std::to_string(line_number)
                );
            }

            if (volume <= 0) {
                throw std::runtime_error(
                    "Volume is negative or zero on line " + std::to_string(line_number)
                );
            }

            return volume;

        } catch (const std::invalid_argument&) {
            throw std::runtime_error(
                "Invalid volume on line " + std::to_string(line_number)
            );
        } catch (const std::out_of_range&) {
            throw std::runtime_error(
                "Volume out of range on line " + std::to_string(line_number)
            );
        }
    }
    
    std::int64_t parse_timestamp(const std::string& text, std::size_t line_number, std::int64_t previous_timestamp) {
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
                throw std::runtime_error(
                    "Invalid timestamp on line " + std::to_string(line_number)
                );
            }

            if (previous_timestamp > timestamp) {
                throw std::runtime_error(
                    "Timestamp out of order on line " + std::to_string(line_number)
                );
            }

            return timestamp;

        } catch (const std::invalid_argument&) {
            throw std::runtime_error(
                "Invalid timestamp on line " + std::to_string(line_number)
            );
        } catch (const std::out_of_range&) {
            throw std::runtime_error(
                "Timestamp out of range on line " + std::to_string(line_number)
            );
        }
    }
}

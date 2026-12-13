#include "csv_input.hpp"
#include "csv_input_validator.hpp"

#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <cmath>
#include <expected>
#include <format>

std::expected<std::vector<Trade>, std::string> getMarketData(const std::string& inputString) {
    std::vector<Trade> data{};
    std::ifstream file{inputString};
    std::string row{};

    if(file.is_open()) {
        std::size_t line_number{1};

        //Header row. 
        std::getline(file,row);

        if (row != "timestamp,price,volume") {
            return std::unexpected("Invalid CSV header");
        }

        while(std::getline(file, row)){
            ++line_number;

            std::int64_t previous_timestamp = data.empty() ? 0 : data.back().timestamp_ms;

            const auto trade {csv_validator::parse_trade(row, line_number, previous_timestamp)};
            if(!trade) return std::unexpected(trade.error());

            data.push_back(trade.value());
        }

    } else {
        return std::unexpected(
            std::format("Could not read file at: {}",inputString)
        );
    }

    return data; 
}


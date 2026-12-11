#include "csv_input.hpp"

#include <optional>
#include <vector>
#include <fstream>
#include <string>
#include <string_view>
#include <sstream>

std::optional<std::vector<Trade>> getMarketData(const std::string& inputString) {
    std::vector<Trade> data{};
    std::ifstream file{inputString};
    std::string row{};

    if(file.is_open()) {
        std::stringstream stringStream;

        //Removes the header row. 
        std::getline(file,row);
        while(std::getline(file, row)){
            stringStream.clear();
            stringStream.str(row);
            std::string timestampText, priceText, volumeText;
            std::getline(stringStream, timestampText, ',');
            std::getline(stringStream, priceText, ',');
            std::getline(stringStream, volumeText, ',');

            std::int64_t timestamp_ms = std::stoll(timestampText);
            double price = std::stod(priceText);
            int volume = std::stoi(volumeText);

            Trade trade{timestamp_ms, price, volume};

            data.push_back(trade);
        }

    } else {
        return std::nullopt;
    }

    return data; 
}

#pragma once
#include "domain/strategy.hpp"

#include <string>
#include <cstdint>
#include <expected>


struct Cli_input {
    std::string market_data;
    Strategy_type strategy;
    std::int64_t capital;
};

enum class Cli_input_error {
    BAD_FILE_PATH,
    INVALID_ARG,
    INVALID_STRATEGY,
    HELP,
    OUT_OF_RANGE,
    BAD_CONVERSION,
    MISSING_CAPITAL,
};

namespace cli {
    std::expected<Cli_input, Cli_input_error> parse_cli(char* argv[], int argc);
    void handle_error(Cli_input_error error);
}
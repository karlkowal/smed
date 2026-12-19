#include "input/csv/csv_input.hpp"
#include "replay/replay.hpp"
#include "cli/cli.hpp"

#include <cstdio>
#include <print>

void print_trade(const Trade& trade) {
    std::println("Timestamp {}, Price {}, Volume {}", trade.timestamp_ms, trade.price, trade.volume);
}

int main(int argc, char* argv[])
{
    const auto input = cli::parse_cli(argv, argc);
    if (!input) {
        cli::handle_error(input.error());
        return input.error() == Cli_input_error::HELP ? 0 : 1;
    }

    const auto market_data = getMarketData(input->market_data);
    if (!market_data) {
        std::println(stderr, "{}", market_data.error());
        return 1;
    }

    replay(market_data.value(), print_trade);
    return 0;
}

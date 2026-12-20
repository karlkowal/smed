#include "input/csv/csv_input.hpp"
#include "replay/replay.hpp"
#include "cli/cli.hpp"

#include <cstdio>
#include <print>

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

    //Just for testing replay function and callback.
    std::size_t count{};
    std::int64_t first_time{};
    std::int64_t last_time{};
    auto callback = [&count, &last_time, &first_time](const Trade &trade) {
        ++count;
        if(count == 1) {
            first_time = trade.timestamp_ms;
        }
        last_time = trade.timestamp_ms;
    };

    replay(market_data.value(), callback);

    std::println("Trades processed: {}", count);
    std::println("First timestamp: {}", first_time);
    std::println("Last timestamp: {}", last_time);

    return 0;
}

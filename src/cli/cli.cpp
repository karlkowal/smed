#include "cli.hpp"

#include <cstdio>
#include <expected>
#include <string_view>
#include <print>
#include <array>

namespace {
    std::expected<Strategy_type, Cli_input_error> validate_strategy(int argc, char *argv[], int current_index);
    std::expected<std::int64_t, Cli_input_error> validate_capital(int argc, char *argv[], int current_index);
}

namespace cli {
    std::expected<Cli_input, Cli_input_error> parse_cli(char* argv[], int argc) {
        Cli_input input {};
        input.strategy = Strategy_type::BuyAndHold;

        for (int i = 1; i < argc; ++i) {
            const std::string_view arg{argv[i]};

            if (arg == "--help" || arg == "-h") {
                return std::unexpected(Cli_input_error::HELP);
            }
            else if (arg == "--data" || arg == "-d") {
                if (argc <= i + 1){
                    return std::unexpected(Cli_input_error::INVALID_ARG);
                } 

                input.market_data = argv[++i];
            }
            else if (arg == "--strategy" || arg == "-s") {
                auto strategy {validate_strategy(argc, argv, i)};
                if(!strategy){
                    return std::unexpected(strategy.error());
                }

                input.strategy = strategy.value();
            }
            else if (arg == "--capital" || arg == "-c") {
                auto capital {validate_capital(argc, argv, i)};
                if(!capital) {
                    return std::unexpected(capital.error());
                }

                input.capital = capital.value();

            }
            else {
                return std::unexpected(Cli_input_error::INVALID_ARG);
            }
        }

        if (input.market_data.empty()) {
            return std::unexpected(Cli_input_error::BAD_FILE_PATH);
        }

        if (input.capital <= 0) {
            return std::unexpected(Cli_input_error::MISSING_CAPITAL);
        }

        return input;
    }
    
    void handle_error(Cli_input_error error) {
        switch (error) {
    
            case Cli_input_error::HELP:
                std::println("Usage: smed --data <file.csv> [--strategy <name>] [--capital <integer>]\n"
                             "  -d, --data       Path to the trades CSV file\n"
                             "  -s, --strategy   Strategy name (reserved for future use)\n"
                             "  -c, --capital    Capital as an integer\n"
                             "  -h, --help       Show help and exit");
                break;

            case Cli_input_error::INVALID_STRATEGY:
                std::println(stderr, "Invalid strategy. This version only supports market data replay. Omit --strategy.");
                break;
    
            case Cli_input_error::OUT_OF_RANGE:
                std::println(stderr, "Value out of range for --capital. Use a signed 64-bit integer.");
                break;

            case Cli_input_error::MISSING_CAPITAL: 
                std::println(stderr, "Missing or invalid starting capital. Use --capital with a positive integer.");
                break;

            case Cli_input_error::BAD_CONVERSION:
                std::println(stderr, "Invalid conversion for capital.");
                break;

            case Cli_input_error::INVALID_ARG:
                std::println(stderr, "Invalid arguments. Run 'smed --help' for usage.");
                break;
    
            case Cli_input_error::BAD_FILE_PATH:
                std::println(stderr, "Invalid CSV path. Use --data <file.csv> to specify a readable file.");
                break;
    
        }
    }
}
namespace{
    std::expected<Strategy_type, Cli_input_error> validate_strategy(int argc, char *argv[], int current_index) {
        if (argc <= current_index + 1){
            return std::unexpected(Cli_input_error::INVALID_ARG);
        } 

        std::string_view strategy_text {argv[++current_index]};

        constexpr std::array strategies{
            std::pair{"buy_and_hold", Strategy_type::BuyAndHold}
        };
    
        const auto it = std::ranges::find_if(strategies,[strategy_text](const auto& strategy) {
            return strategy.first == strategy_text;
        });
    
        if (it == strategies.end()) {
            return std::unexpected(Cli_input_error::INVALID_STRATEGY);
        }
    
        return it->second;
    }

    std::expected<std::int64_t, Cli_input_error> validate_capital(int argc, char *argv[], int current_index) {
        if (argc <= current_index + 1) {
            return std::unexpected(Cli_input_error::INVALID_ARG);
        } 

        try {
            std::size_t pos{};
            const std::string capital_string{argv[++current_index]};
            const auto capital {std::stoll(capital_string, &pos)};
            if (capital_string.size() != pos) {
                return std::unexpected(Cli_input_error::BAD_CONVERSION);
            }

            return capital;
        } catch (std::out_of_range&) {
            return std::unexpected(Cli_input_error::OUT_OF_RANGE);
        } catch (std::invalid_argument&) {
            return std::unexpected(Cli_input_error::INVALID_ARG);
        }
    }


}

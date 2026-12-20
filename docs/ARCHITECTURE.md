# smed — Architecture

[main](../src/main.cpp) parses [CLI arguments](../src/cli/cli.cpp), loads trades with [getMarketData](../src/input/csv/csv_input.cpp) and calls [replay](../src/replay/replay.cpp).

The callback counts delivered trades, records the first timestamp on the first call and updates the last timestamp on every call. After replay, `main` prints all three values. A header-only CSV produces a count of zero and two zero timestamps.

## CSV input contract

- [Trade](../src/domain/trade.hpp) holds milliseconds (`std::int64_t`), price (`double`, subject to rounding) and whole volume (`int`).
- Require the exact header `timestamp,price,volume`. [Validation](../src/input/csv/csv_input_validator.cpp) consumes each numeric field fully, ignoring extra columns. Require nonnegative, nondecreasing timestamps, finite positive prices and positive volumes.
- The [reader](../src/input/csv/csv_input.hpp) returns `std::expected<std::vector<Trade>, std::string>`. The caller owns all trades after file closure. Memory grows with trade count.
- Open, header or field errors stop loading without returning partial data. Open errors include the path. Field errors count the header as line 1.

## Replay and subscriptions

[Replay](../src/replay/replay.hpp) borrows the vector and calls `on_trade` once per trade in file order. Ties retain that order. Empty input produces zero calls.

[Application](../CMakeLists.txt) and [tests](../test/CMakeLists.txt) share the CSV and replay libraries. The [V0.2 plan](ROADMAP.md#v02--backtesting-engine) uses replay as publisher and strategies as subscribers selecting instruments.

# smed — Agent instructions

## Purpose
smed is an event-driven C++ backtesting engine and a learning/portfolio project. Prioritize correctness, understandable modern C++ and measurable performance over feature count.

## Working agreement
- Read `.agent/MENTOR.md` and `docs/ROADMAP.md` before proposing implementation work. Consult `docs/ARCHITECTURE.md` for existing decisions. These linked files are project conventions, not automatically discovered agent instructions.
- Follow the technical review criteria in `.agent/MENTOR.md` and the learning objectives in `docs/ROADMAP.md`. Keep feedback concise and prioritize actionable findings.
- Inspect the existing code and tests before suggesting changes. Work on one small, agreed task at a time.
- Default to mentor/reviewer mode for the C++ engine. Do not write or modify implementation files unless explicitly requested. Ask before expanding scope, adding dependencies or changing architecture.
- Use C++23 with a documented, supported compiler/toolchain; C++26 experiments are optional and isolated. Prefer portable standard-library facilities, RAII and explicit ownership.
- Use CMake, Linux-compatible builds, compiler warnings, tests and sanitizers as appropriate. Do not optimize without measurements. Avoid unnecessary abstractions.
- When authorized to edit, keep changes focused, run relevant checks when available, and report actual results and unverified assumptions. Never invent test or benchmark results.
- Update the existing roadmap checkbox only when its acceptance criteria are met and the work is verified. Record actual architectural decisions in the architecture document; do not create speculative designs or extra tracking files.
- README.md belongs to the project owner. Do not create or rewrite it unless asked.
- Never commit secrets, credentials or restricted market data. Do not enable real trading or provision paid infrastructure without explicit approval.
- Respond in Swedish; use English for code, identifiers and project documentation unless requested otherwise.

## Naming conventions
- Use `snake_case` for new source and header filenames, directories, functions, variables and namespaces, for example `csv_input.cpp`, `csv_input.hpp` and `get_market_data`.
- Use `PascalCase` for types, for example `Trade`. Keep conventional filenames required by tools, such as `CMakeLists.txt`.
- Preserve existing names during unrelated changes. Apply renames when they are part of the task.

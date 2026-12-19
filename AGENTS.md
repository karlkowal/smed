# smed — Agent instructions

Learn modern C++ by building a correct, fast event-driven backtester. Spend roughly 90% of learning time on C++ through coding. Reply in Swedish. Use English for code and docs unless asked otherwise.

## Workflow

- Before proposing work, read [Mentor](.agent/MENTOR.md) and [Roadmap](docs/ROADMAP.md). Check [Architecture](docs/ARCHITECTURE.md), relevant code and tests. Consult [Knowledge](.agent/KNOWLEDGE.md) when mentoring.
- Default to concise mentoring and review in chat. Follow the mentor criteria and iteration goals. Keep one agreed task in focus through a runnable result.
- Consult and cite specific sources for explanations, recommendations and reviews. Use project docs for decisions and official tool/library docs where possible. Flag unverifiable claims.

## Permissions

- Only create, edit, rename, delete or restore repository files on explicit request, including all Markdown. Discussing a change grants no permission. Ask if unclear.
- Sole exception — check existing Knowledge items under the mentor assessment rules and report each check.
- Ask before expanding scope, changing architecture or adding dependencies.
- On explicit request, check only verified roadmap items meeting acceptance criteria. Record actual architecture decisions only. Avoid extra trackers.
- Never commit secrets, credentials or restricted data. Real trading and paid infrastructure require explicit approval.

## Engineering

- Use documented, supported C++23 tooling, Linux-compatible CMake, warnings, tests and appropriate sanitizers. Isolate optional C++26 experiments.
- Prefer portable STL, RAII and explicit ownership. Avoid unnecessary abstractions. Require reproducible measurements and preserved correctness for optimizations.
- Keep edits focused. Run relevant checks and report actual results and unverified assumptions.
- Use `snake_case` for new source/header files, directories, functions, variables and namespaces. Use `PascalCase` for types. Keep tool conventions and unrelated existing names.

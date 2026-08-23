# Code smell audit — commit `main` (b3ecddd, single-player baseline)

Confidence levels per `review-accuracy-calibration`: C4 (near-certain) down to C1 (weak guess).

| # | Smell | Location (file:line) | Confidence | Note |
|---|-------|----------------------|------------|------|
| 1 | Long Method | `SnakeGame.cpp:117-207` (`main`) | C4 | `main()` mixes setup, input handling, platform-specific key parsing, movement, collision, scoring, and the replay loop in one ~90-line function. |
| 2 | Switch/conditional duplication (platform branching) | `SnakeGame.cpp:26-33`, `55-72`, `86-92` | C3 | `#ifdef _WIN32 / #else` blocks repeated for sleep, clear-screen, and kbhit/getch, each re-deriving the same platform check instead of one abstraction. |
| 3 | Comments standing in for structure | `GameGrid.cpp` (throughout, e.g. `GameGrid.cpp:18-19`, `260+`) | C2 | Large commented-out blocks (old Windows-only cursor code) left beside their replacements rather than deleted. |
| 4 | Data Class tendency | `Snake.h:8-10` (`struct Point`) | C2 | `Point` is a bare data holder; acceptable at this size, flagged only because `Food` and `Snake` both reach into `.x`/`.y` directly rather than through behavior. |
| 5 | Magic numbers | `SnakeGame.cpp:129` (`GameGrid grid(20, 20)`), `Snake.cpp` scoring `+= 10` | C2 | Grid size and score increment are inline literals with no named constant. |

Classes are still small at this commit (`Snake.cpp` 83 lines, `Food.cpp` 62 lines) — no findings beyond the five above.

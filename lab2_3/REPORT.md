# Lab 2_3 — Group A__


---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | Claude (web chat), operating on the repository directly through its sandbox — no local CLI tool or paid CLI subscription was available. |
| `ubiquitous-language` install route | Paste fallback: the skill has no CLI to install into, so `it643-content/skills/ubiquitous-language/SKILL.md` was read and followed verbatim as the first instruction of the session, per the assignment's documented fallback for tools with no skill mechanism. |
| `refactoring/` pack install route | Same paste fallback — `detect-code-smells/SKILL.md` and `review-accuracy-calibration/SKILL.md` were read directly from `it643-content/skills/refactoring/` and followed as written. |

Nothing failed to install; there was simply nothing to install a skill *into* (no Claude Code, no
IDE agent available locally). The paste route is the documented fallback and, per the
assignment, costs no marks. This route also meant the agent could read and edit the actual repo
files and git history directly, rather than only producing text to be copy-pasted by hand.

---

## 2. What I changed in the glossary — [4]

The generated file is at `lab2_3/UBIQUITOUS_LANGUAGE.md`. It was built strictly from `file:line`
evidence in the five source files (no conversation to draw from, since this was a fresh
`--code`-only run). Two things were deliberately kept out rather than invented: a "Player" row
was *not* added as if it already existed in code — it is listed only under "Code drift" as
*(absent)*, since at the time of the run the codebase had no such concept, only `snake1`/`snake2`
variable pairs. Similarly "Head" was flagged as an *unnamed* domain concept (always accessed as
`body[0]`) rather than given a fake code citation. The "Round" and "Collision" definitions were
tightened to specifically describe the two-snake, first-to-collide-loses rule actually
implemented in `SnakeGame.cpp`, rather than a generic single-player description, since that is
what the Lab-1 branch head actually behaves like.

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (the code as you received it) and `lab2_3/audits/lab1-head.md`
(after your Lab-1 PR).

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 4 | `SnakeGame.cpp:185-215` (per-snake collision code duplicated) |
| Smells my Lab-1 PR **left untouched** | 3 | `SnakeGame.cpp:117` (pre-existing Long Method, made worse in degree) |
| Smells my Lab-1 PR **removed** | 0 | — |

The third row is zero. Left in.

---

## 4. Rejected candidates — [6]

| smell reported | `file:line` | why it does not hold |
|---|---|---|
| Data Class | `Snake.h:8` (`struct Point`) | `Point` is a bare `{x, y}` pair with no behaviour, which matches the catalog definition on paper. But it is used exactly as a coordinate primitive throughout — no validation, invariants, or logic ever accumulates around it in either commit. Wrapping it in a class would add ceremony without moving any real responsibility, so this does not hold as an actionable finding here. |
| Switch Statements | `Snake.cpp:44` (`switch (currentDirection)`) | The catalog's fix is "replace with polymorphism" because switches on type code usually *grow* as new types appear. This switch has a fixed, closed set of four cardinal directions that has not changed since the game's first commit and has no plausible fifth case — polymorphism here would trade four `case` lines for four subclasses with no reduction in real complexity. |
| Large Class | `GameGrid.cpp:1-436` (436 lines, over the tool's line-count threshold) | Most of the length is verbatim ASCII/emoji art for the game-over and header screens (`GameGrid.cpp:170-256`, `GameGrid.cpp:260-350`), not behavioural logic. The class has exactly two real responsibilities (draw the grid, draw the end screen) and splitting it along line count alone would not reduce coupling or the number of reasons it changes — it would just move string literals to a second file. |

---

## 5. Commit map — [7]

Printed by `bash lab2_3/check-lab2_3.sh` on `lab2_3/design-first`:

| # | sha | subject | what it is |
|---|---|---|---|
| 1 | `1d7195b` | Add ubiquitous language glossary (edited) | glossary |
| 2 | `5e6a18d` | Report code smells at main (report only, no edits) | smell report |
| 3 | `26ea25e` | Refactor: represent snake count as players.size(), not separate variables | **the refactor, alone** |
| 4 | `d5ce2da` | Add second player | **the feature, alone** |

---

## 6. Two-run measurement — [4]

Run 1 is the Lab-1 branch (`main` → `feat/multiplayer`, commit `f0b03c3`, measured directly with
`git diff --shortstat` against `main` since no separate Lab-1 report file existed to copy numbers
from). Run 2 is commit 4 alone (`26ea25e` → `d5ce2da`), as printed by the checker.

| | Run 1 (Lab 1) | Run 2 (commit 4) |
|---|---|---|
| Smells introduced | 4 | 2 |
| Lines changed, `git diff --shortstat -w` | 6 files, 193 insertions/deletions combined | 5 files, 113 insertions(+), 62 deletions(-) |
| Lines changed, **raw** (no `-w`) | 6 files, 198 insertions(+), 73 deletions(-) | 5 files, 119 insertions(+), 68 deletions(-) |
| Functions reached | 4 (`main`, `drawGameGrid`, `showGameOver`, `randomFoodPosition`) | 4 (same four) |
| Prompts to working code | not directly comparable — done in one continuous agentic session, not turn-counted chat prompts | same — one continuous session |
| Wall-clock time | not recorded (Lab-1 `LLM-LOG.md` does not log it either) | not instrumented in this sandbox session |

Commit 3 (the refactor) on its own, exact checker output:

```
commit 4, the feature   -w  : 5 files changed, 113 insertions(+), 62 deletions(-)
commit 4, the feature   raw : 5 files changed, 119 insertions(+), 68 deletions(-)
commit 3, the refactor  -w  : 1 file changed, 38 insertions(+), 17 deletions(-)
commit 3, the refactor  raw : 1 file changed, 47 insertions(+), 26 deletions(-)
```

Smells introduced dropped from 4 to 2 between the two runs: duplicate collision code, duplicate
food-check code, and the missing-Player shotgun-surgery smell are all gone in run 2 (replaced by
loops over `vector<Player>`); only the Long Parameter List smell on `Food::randomFoodPosition`
and `GameGrid::drawGameGrid`/`showGameOver` remains, since those signatures were kept
compatible with the original two-explicit-snake shape rather than further generalized (out of
scope for "add the feature, nothing more").

---

## 7. Analysis Q1–Q2 — [5]

**Q1.** Commit 3 fixes the **Shotgun-Surgery / missing-Player-abstraction smell** identified in
`lab2_3/audits/lab1-head.md` (#4): before the refactor, there was no single place that said "how
many snakes exist" — it was implied by how many hand-named variables (`snake1`, `snake2`,
`score1`, `score2`, `direction1`, `direction2`) a developer remembered to write. Before, adding a
snake meant touching five separate sites by hand and hoping none were missed. After, the count is
`players.size()`, and every per-snake rule in `main()` (movement, wall/self collision, food-check)
is written once as a loop over `players`, so it runs correctly regardless of how many players
exist — a third player would need one more `push_back`, not five more hand-edits.

**Q2.** Commit 4 vs. the Lab-1 diff: total line change dropped (198/193 vs. 119/113, raw/`-w`),
and the *kind* of change is different — Lab-1's diff is mostly copy-pasted collision/food blocks
with variable names swapped, while commit 4's diff is mostly signature/rendering changes in
`Food.cpp`/`GameGrid.cpp` plus new loop-based logic in `main()`. What did **not** improve: the
`Food` and `GameGrid` function signatures are still hard-coded to exactly two snakes (Long
Parameter List persists) — the refactor only reached `main()`, not those two collaborators, so
part of the original shotgun-surgery risk survives outside `SnakeGame.cpp`.

---

## 8. Analysis Q3–Q4 — [5]

**Q3.** No. `LLM-LOG.md` on the Lab-1 branch shows the agent noted two structural observations
before writing code — "the original took a single `int finalScore` and had no concept of player
identity" and a key-conflict note about `WASD` — but explicitly says both "were noted in the
implementation plan before any code was written, consistent with the assignment's instruction
not to act on restructuring findings." It never suggested extracting a `Player` concept or doing
the refactor first; it went straight from noticing the signature problem to patching the
signature. For it to have proposed restructuring, the prompt would likely have needed to ask
something like "before adding the feature, tell me if the current design will make this awkward"
rather than "make it multiplayer" — the agent answered the question it was asked.

**Q4.** Honestly: verification was a manual compile-and-read, not a behavioural check. The
refactor commit was confirmed to **compile** cleanly (`g++ -std=c++17 -c SnakeGame.cpp`,
returncode 0) and the loop logic was read side-by-side against the original single-`if` logic to
confirm it does the same thing for one player. That is evidence of *no compile break* and a
*plausible* behavioural match, not proof — the game was never actually played interactively
(this is a keyboard/terminal game, not runnable non-interactively in this sandbox). To actually
know, we would need either a scripted input harness that drives fixed keypresses through both the
pre- and post-refactor binaries and diffs the resulting game states/output, or a small unit test
around `Snake::move`/`isCollision` exercised the same way before and after. Neither exists for
this codebase, so "it compiled and I read the diff" is the true, if weak, level of confidence
here.

---

Sections 7 and 8 together: **500 words maximum.**

## If you did not finish

Everything in the eight sections above was completed. One caveat worth flagging: Run 1's numbers
were computed directly from `git diff --shortstat main feat/multiplayer` rather than copied from
a saved Lab-1 report file, because no such file existed in the delivered zip — if your actual
Lab-1 submission logged different numbers, use those instead and note the discrepancy.

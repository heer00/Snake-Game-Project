# Code smell audit — commit `f0b03c3` (Lab-1 branch head, `feat/multiplayer`)

Confidence levels per `review-accuracy-calibration`: C4 (near-certain) down to C1 (weak guess).

| # | Smell | Location (file:line) | Confidence | Note |
|---|-------|----------------------|------------|------|
| 1 | Long Method (worse than at `main`) | `SnakeGame.cpp:117-232` (`main`) | C4 | Grew from ~90 to ~115 lines; still one function doing setup, dual input handling, dual movement, dual collision, dual scoring, and replay. |
| 2 | Duplicate Code — per-snake collision checks | `SnakeGame.cpp:185-215` | C4 | Wall/self collision (`snake1.isCollision()` / `snake2.isCollision()`) and head-vs-other-body collision are each written twice, once per snake, with only the variable names swapped. |
| 3 | Duplicate Code — per-snake food checks | `SnakeGame.cpp:222-232` | C4 | Identical food-collision-and-grow block repeated for `snake1`/`score1` and `snake2`/`score2`. |
| 4 | Shotgun Surgery risk — no Player abstraction | `SnakeGame.cpp:126,134-136,144-176,196-232`; `GameGrid.cpp` (`drawGameGrid`, `showGameOver` signatures); `Food.cpp:22` (`randomFoodPosition` takes two body vectors) | C4 | There is no single place representing "a player." Every one of these five sites had to be edited by hand to go from one snake to two; a third snake would require the same shotgun edit across all of them again. This is the "how many snakes there are" smell Part D targets. |
| 5 | Long Parameter List | `Food::randomFoodPosition(const vector<Point>&, const vector<Point>&)` — `Food.h:14`; `GameGrid::drawGameGrid(const Snake&, const Snake&, const Food&, int, int)` — `GameGrid.h:21`; `showGameOver(int, int, int)` — `GameGrid.h:19` | C3 | Each grew a parameter per snake instead of taking a collection of players. |
| 6 | Switch/conditional duplication (platform branching) | `SnakeGame.cpp:26-33`, `55-72`, `154-176` | C3 | Same pre-existing platform-branch duplication from `main`, now also duplicated inside the new per-snake input block for P1 arrow keys. |
| 7 | Comments standing in for structure | `GameGrid.cpp` (unchanged commented-out blocks) | C2 | Same as `main` — untouched by this feature. |

## Delta summary (used in REPORT.md §3)

- **Introduced:** #2, #3, #4, #5 (new duplication and a parameter-list smell that did not exist at `main`, since there was only one snake to duplicate).
- **Left untouched:** #1 (`SnakeGame.cpp:117`, pre-existing, made worse in degree but not new in kind), #6, #7.
- **Removed:** none.

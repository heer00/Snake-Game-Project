# Ubiquitous Language

## Core entities

| Term         | Definition                                                                 | Aliases to avoid | In code |
| ------------ | --------------------------------------------------------------------------- | ----------------- | ------- |
| **Snake**    | A player-controlled body of connected grid cells that moves each tick and grows when it eats **Food** | Player, Body | `class Snake` — `Snake.h:12` |
| **Segment**  | A single grid cell occupied by part of a **Snake**'s body                  | Piece, Cell | `struct Point` (used as body element) — `Snake.h:8`, `Snake.h:19` |
| **Head**     | The frontmost **Segment** of a **Snake**, whose position determines collisions and eating | Front | `body[0]` — `Snake.cpp:60`, `Snake.cpp:32` ⚠ |
| **Food**     | A single grid cell that increases a **Snake**'s **Score** and length when its **Head** reaches it | Apple, Fruit | `class Food` — `Food.h:8` |
| **Grid**     | The bounded rectangular playing field a **Snake** moves within             | Board, Screen | `class GameGrid` — `GameGrid.h:10` |
| **Direction**| The one of four cardinal headings (`W`/`A`/`S`/`D`) a **Snake** currently moves in | Heading | `currentDirection`, `char direction` — `Snake.h:16`, `SnakeGame.cpp:130` |
| **Score**    | The number of points a **Snake** has earned by eating **Food**             | Points | `score1`, `score2` — `SnakeGame.cpp:134-135` ⚠ |
| **Collision**| The condition where a **Snake**'s **Head** overlaps the **Grid** boundary, its own body, or the other **Snake**'s body, ending that **Snake**'s turn in the round | Crash | `isCollision()` — `Snake.cpp:69`; inline head/body checks — `SnakeGame.cpp:196-215` ⚠ |
| **Loser**    | The **Snake** whose **Collision** ended the round                          | — | `int loser` — `SnakeGame.cpp:136` |
| **Round**    | One play-through from a fresh **Grid** to a **Collision** (or quit)        | Game, Session | `while (!gameOver)` loop — `SnakeGame.cpp:139` |

## Relationships

- A **Round** contains exactly two **Snakes** (hardcoded, not modeled as a count).
- A **Snake** is made of one or more **Segments**; the first is its **Head**.
- A **Collision** ends a **Round** and assigns a **Loser**.
- A **Grid** hosts exactly one **Food** cell at a time, which is relocated after being eaten.

## Example dialogue

> **Dev:** "When a **Snake**'s **Head** reaches the **Food**, does the whole **Grid** get redrawn immediately?"
> **Domain expert:** "Yes — eating **Food** increases that **Snake**'s **Score**, grows it by one **Segment**, and a new **Food** is placed before the next tick."
> **Dev:** "And a **Collision** with the other **Snake**'s body — does that end the **Round** for both **Snakes**?"
> **Domain expert:** "No, only the **Snake** that collided becomes the **Loser**; the **Round** ends either way once any **Collision** happens."

## Flagged ambiguities

- "score" refers to a `int` value tracked once per **Snake** (`score1`, `score2`) rather than as a property of a single **Player**/**Snake** concept — there is no shared **Player** abstraction, so the same logic (movement, collision, scoring) is duplicated per snake instead of being expressed once.
- "Head" is never named in code — it is always accessed as `body[0]` (`Snake.cpp:32`, `Snake.cpp:60`, and again in `SnakeGame.cpp:196-215`). The concept exists in the domain (used above) but has no code representation.

## Code drift

| Canonical term | Called in code | Location | Note |
| --------------- | --------------- | -------- | ---- |
| **Player**     | *(absent — represented only as `snake1`/`snake2` variable pairs)* | `SnakeGame.cpp:126-136`, `SnakeGame.cpp:196-232` | There is no single place that knows "how many snakes exist" — every rule (movement, food-check, collision-check, scoring) is written twice, once per snake, instead of once per **Player**. |
| **Head**       | `body[0]`       | `Snake.cpp:32`, `Snake.cpp:60`, `SnakeGame.cpp:196-215` | Domain concept with no named accessor; every caller re-derives it. |

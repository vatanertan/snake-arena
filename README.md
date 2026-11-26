# Snake Arena

A deterministic multi-snake simulation engine written in C++11. The engine models a dynamic 2D grid arena where multiple snakes navigate obstacles, consume food, sever rivals' bodies, and compete on a real-time sorted leaderboard using custom pointer-based data structures and RAII memory management.

## Architecture & Data Structures

- **Dynamic 2D Matrix (`Board`):** Manages a dynamically allocated `char**` grid (`rows x cols`) supporting walls (`#`), food (`*`), snake heads (`A`–`Z`), and snake body segments (`a`–`z`) with custom destructors and move semantics.
- **Doubly Linked List (`SnakeBody` & `Segment`):** Stores each snake's body from `head` to `tail`, enabling $O(1)$ head advancement (`pushFront`), $O(1)$ tail removal (`popBack`), in-place body reversal (`reverse`), and mid-body severing (`splitAt`) when bitten by another snake.
- **Sorted Singly Linked List (`Leaderboard` & `RankNode`):** Maintains live rankings ordered by descending score with alphabetical tie-breaking by snake ID, dynamically repositioning entries upon score updates.
- **Turn-Order Linked List (`Arena` & `Snake`):** Tracks active snakes in spawn order and resolves movement, wall collisions, self-bites, tail-chasing, body severing, and head-on length comparisons per simulation tick.

## Supported Simulation Commands

| Command | Description |
| :--- | :--- |
| `INIT_BOARD <rows> <cols>` | Allocates a new empty grid and resets arena state |
| `WALL <row> <col>` | Places an impassable wall obstacle on an empty cell |
| `FOOD <row> <col>` | Spawns a food item on an empty cell |
| `SPAWN <id> <row> <col> <dir> <len>` | Spawns snake `<id>` facing `UP`, `DOWN`, `LEFT`, or `RIGHT` |
| `TURN <id> <dir>` | Updates heading unless the target cell collides with the snake's neck |
| `REVERSE <id>` | Reverses the snake's doubly linked body in place and updates direction |
| `TICK [n]` | Advances the simulation by `1` (or `n`) ticks |
| `PRINT_BOARD` | Renders the current 2D arena grid |
| `PRINT_SNAKES` | Displays active snakes, headings, scores, and segment coordinates |
| `PRINT_LEADERBOARD` | Prints the current sorted ranking table |

## Project Structure

```text
snake-arena/
├── src/
│   ├── main.cpp
│   ├── Arena.h
│   ├── Arena.cpp
│   ├── Board.h
│   ├── Board.cpp
│   ├── Snake.h
│   ├── Snake.cpp
│   ├── SnakeBody.h
│   ├── SnakeBody.cpp
│   ├── Segment.h
│   ├── Segment.cpp
│   ├── Leaderboard.h
│   ├── Leaderboard.cpp
│   ├── Enums.h
│   └── Enums.cpp
├── tests/
│   ├── sample_inputs/
│   │   ├── t1_basic.txt
│   │   ├── t2_bite.txt
│   │   ├── t3_headon.txt
│   │   ├── t4_self_wall.txt
│   │   ├── t5_reverse_errors.txt
│   │   └── t6_leaderboard.txt
│   └── expected_outputs/
│       ├── t1_basic.txt
│       ├── t2_bite.txt
│       ├── t3_headon.txt
│       ├── t4_self_wall.txt
│       ├── t5_reverse_errors.txt
│       └── t6_leaderboard.txt
├── Makefile
├── .gitignore
└── README.md
```

## Compilation & Running

1. Build the executable using `make` (or compile directly with `g++`):
   ```bash
   make
   # Or without make:
   g++ -std=c++11 -Wall -Wextra -Isrc src/*.cpp -o SnakeArena
   ```

2. Run a simulation scenario:
   ```bash
   ./SnakeArena tests/sample_inputs/t1_basic.txt
   ```

3. Verify output against expected test results:
   ```bash
   ./SnakeArena tests/sample_inputs/t2_bite.txt | diff - tests/expected_outputs/t2_bite.txt
   ```

4. Optional memory leak verification (Linux with Valgrind):
   ```bash
   make mem INPUT=tests/sample_inputs/t4_self_wall.txt
   ```
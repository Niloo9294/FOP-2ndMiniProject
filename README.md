# Variable-Sized Tic-Tac-Toe (Xs & Os) in C

A modular, cross-platform terminal implementation of **Variable-Sized Tic-Tac-Toe** written in C. Developed as part of a Fundamentals of Programming coursework, this game extends the classic 3×3 grid into dynamic board sizes with customizable winning streak conditions.

---

## 🎮 Key Features

- **Custom Board Dimensions**: Configure the game board size \\(N \times N\\) anywhere between **3×3 and 10×10**.
- **Configurable Win Conditions**: Choose the consecutive sequence length required to win (between **3 and 6**, with \\(M \le N\\)).
- **Multi-Band Diagonal Win Detection**: Evaluates horizontal, vertical, main diagonal, and anti-diagonal streaks across all sub-matrix bands.
- **Interactive ANSI Terminal UI**: Features ASCII welcome art, distinct ANSI color highlights for prompts/errors, and cross-platform screen clearing (`system("@cls || clear")`).
- **Player & Match Tracking**: 
  - Dynamic registration of two players with unique static IDs and score tracking across games.
  - Turn-by-turn input validation (invalid or occupied coordinates prompt error notices).
  - Post-match breakdown of symbols used (total `X` and `O` marks placed).

---

## 📐 Game Rules

1. **Setup**: Player 1 plays as **`X`** and Player 2 plays as **`O`**.
2. **Parameters**: The board size (\\(N\\)) and required consecutive marks (\\(M\\)) are selected before starting.
3. **Turn Progression**: Players take turns choosing cell coordinates `(row, col)` from `0` to `N - 1`.
4. **Winning & Drawing**:
   - The first player to form an uninterrupted horizontal, vertical, or diagonal sequence of length \\(M\\) wins.
   - If all \\(N \times N\\) cells are filled without a winner, the game concludes in a **Draw**.

---

## 🏗️ Project Architecture & Directory Structure

The project strictly adheres to separation of concerns by isolating interface definitions (`include/`) from implementations (`src/`):

```text
├── include/
│   ├── app.h        # Menu system and primary application lifecycle
│   ├── game.h       # Board state, rendering, and win-checking algorithms
│   ├── player.h     # Player profiles, static ID handling, and game condition setup
│   └── util.h       # Utility routines (cross-platform screen clearing)
├── src/
│   ├── app.c        # Main interactive menu, color palettes, and workflow
│   ├── game.c       # Grid logic, dynamic memory allocation, and win evaluation
│   ├── player.c     # Player initialization and game parameter prompts
│   └── util.c       # System console manipulation
└── mini.c           # Main entry point calling run()
```

### Core Data Structures
- `struct player`: Encapsulates player `name`, auto-incremented `ID`, and cumulative `score`.
- `struct conditionofgame`: Stores the configured `board_size` and `condition_of_winning`.
- `struct mark`: Models an individual grid coordinate (`row`, `col`, and `symbol`).
- `struct tictactoe`: Stores the 2D grid (`paper`) along with move counters for `X` and `O`.
- `struct game`: Aggregate structure managing active players, board state, current turn (`'X'` or `'O'`), and rules.

---

## 🧠 Algorithmic Highlight: Win Evaluation

Because the board can be up to $10 \times 10$ with varying win lengths $M$, standard fixed-diagonal checks are insufficient. The win checking engine (`checkforresult`) evaluates:
1. **Row & Column Vectors**: Iterates through each rank and file scanning for consecutive matching non-empty symbols.
2. **Main Diagonals (Top-Left to Bottom-Right)**: Evaluates the primary diagonal and parallel sub-bands offset above and below it.
3. **Anti-Diagonals (Top-Right to Bottom-Left)**: Evaluates the subsidiary diagonal and all parallel sub-bands above and below.

---

## 📋 Menu Commands

| Option | Command | Description |
| :---: | :--- | :--- |
| **`1`** | **HELP** | Displays variant gameplay instructions and coordinate rules. |
| **`2`** | **START A NEW GAME** | Registers player names, sets board parameters, and launches the match. |
| **`3`** | **RESET** | Deallocates heap structures and cleans game instances. |
| **`4`** | **SCORE BOARD** | Displays cumulative head-to-head match scores. |
| **`5`** | **EXIT** | Closes the application. |

---

## 💻 Compilation & Execution

### Prerequisites
- GCC / Clang or any C99+ compliant compiler.

### Build
Compile all source files from the project root:

```bash
gcc -Wall -Wextra mini.c src/app.c src/game.c src/player.c src/util.c -o tictactoe
```

### Run
```bash
./tictactoe
```

---

## 🔬 Development Insights & Future Improvements

### Challenges Documented During Development
- **Matrix Scanning**: Mapping arbitrary-length diagonal sub-bands across non-square sub-regions required manual matrix decomposition on paper to accurately detect win boundaries without buffer overflows.
- **Heap Management**: Managing nested dynamically allocated structures (`struct game`, `struct tictactoe`) highlighted the necessity of consistent pointer ownership when cleaning up memory.

### Future Roadmap
- [ ] Implement game state serialization to save unfinished matches to disk.
- [ ] Add support for 3+ simultaneous players (e.g., symbols `X`, `O`, `Z`).
- [ ] Add an AI single-player opponent using minimax or heuristic streak evaluation.
- [ ] Customizable player ANSI themes and symbol colors.

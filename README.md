# Tic-Tac-Toe Game using Two-Dimensional Arrays and Functions in C

**Course:** `26GE005` — Problem Solving Using C (Mini Project)  
**Institution:** Bannari Amman Institute of Technology, Sathyamangalam  

---

## Project Description

A modular, menu-driven console **Tic-Tac-Toe** game written in C (C11) using a `3x3` two-dimensional character array (`char board[3][3]`) and reusable functions.

### Features
- **Player vs Player (PvP):** Classic two-player turn-based console gameplay (`X` vs `O`).
- **Player vs Computer (PvC):** Rule-based computer opponent (`O`) that takes immediate winning moves, blocks opponent threats, and prioritizes center and corner cells.
- **Session Scoreboard:** Tracks games played, Player X wins, Player O wins, and draws using a `GameStats` structure and pointer passing.
- **How to Play Guide:** Built-in menu option displaying board numbering (`1`–`9`) and win/draw rules.
- **Input Validation:** Safely rejects out-of-range moves, occupied cells, invalid menu choices, and non-numeric input without crashing or looping.

### Syllabus Concepts Used
- **Module 1:** Data types, operators, expressions, `switch`, `do-while`, `while`, `for`, `if-else`, 1D & 2D arrays, string formatting.
- **Module 2:** Modular functions & prototypes (`tic_tac_toe.h`), `typedef struct` (`GameStats`), pointers (`GameStats *stats`, `int *outValue`), structured error handling.

---

## Project Structure

```text
.
├── Makefile
├── README.md
├── src/
│   ├── tic_tac_toe.h   # Constants, GameStats struct, and function prototypes
│   ├── game.c          # Board display, validation, win/draw checks, AI, and match loop
│   └── main.c          # Menu-driven entry point
├── tests/
│   ├── unit_tests.c    # Unit tests for board logic, win checks, and AI move priority
│   └── run_tests.sh    # Automated CLI integration tests
└── screenshots/
    ├── 01_menu_and_rules.png
    ├── 02_pvp_win.png
    └── 03_pvc_and_scoreboard.png
```

---

## How to Compile and Run

### Using `make` (Linux / macOS / MinGW with Make)
```bash
make
./tictactoe
```

### Using `gcc` Directly
```bash
gcc -Wall -Wextra -std=c11 -Isrc src/main.c src/game.c -o tictactoe
./tictactoe
```

*(On Windows with MinGW, run `tictactoe.exe` after compiling.)*

### Run Automated Tests
```bash
make test
```

---

## Output Screenshots

### 1. Main Menu, Rules & Invalid Choice Handling
![Main Menu and Rules](screenshots/01_menu_and_rules.png)

### 2. Player vs Player Match & Input Validation
![Player vs Player Match](screenshots/02_pvp_win.png)

### 3. Player vs Computer Match & Session Scoreboard
![Player vs Computer and Scoreboard](screenshots/03_pvc_and_scoreboard.png)

---

## Team Members

> **Team Number:** `[Team no.]`  
> **Department:** `[Department Name]`  
> **Course Faculty:** `[Faculty name]`

| No. | Name of the Student | Register Number | Contribution |
| :-: | :--- | :--- | :--- |
| 1 | `[Student name 1]` | `[Register no.]` | Game design, board display, and main menu |
| 2 | `[Student name 2]` | `[Register no.]` | Move validation, win/draw detection, and computer AI |
| 3 | `[Student name 3]` | `[Register no.]` | Unit/CLI testing, screenshots, report, and GitHub repo |

# Tic-tac-toe with a minimax AI

A generalised console tic-tac-toe game in C++ with a computer opponent.

- Board size from 3x3 to 10x10, with a configurable number of symbols in a row needed to win.
- Menu modes: player vs AI (player starts), player vs AI (AI starts), player vs player.
- Moves are entered as coordinates such as `A1` or `B3`. Invalid or occupied cells are rejected.
- The AI uses **minimax with alpha-beta pruning** at a search depth of 4. Each candidate move is evaluated in its own thread with `std::async`, and every thread works on its own copy of the board, so no locks are needed.
- When the search does not reach the end of the game, a **heuristic** scores every row, column and diagonal:
  - ±5000 when one move is missing to complete a line,
  - ±250 when two moves are missing,
  - ±5·n for an open line with n symbols.

## Files

- `Board.*`: board state, moves and win detection
- `Game.*`: console menu, game loop and the AI (alpha-beta search and heuristic)
- `main.cpp`: entry point, with an option to play again
- `report.pdf`: report (Polish)

## How to run

```bash
g++ -std=c++17 -O2 *.cpp -o tic-tac-toe
./tic-tac-toe
```

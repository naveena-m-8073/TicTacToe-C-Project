# Tic-Tac-Toe Game in C

Mini Project - **26GE005 Problem Solving Using C** (Project No. 13: Tic-Tac-Toe Game using Two-Dimensional Arrays and Functions)

## Description
A console-based Tic-Tac-Toe game written in C. The 3 x 3 board is stored in a two-dimensional array and the program is divided into small functions.

**Features**
- Two modes: Two Players, and Player vs Computer
- Computer strategy: win if possible, block the opponent, then centre, corner, any free cell
- Checks all rows, columns and diagonals, and detects a draw
- Input validation (letters, out-of-range numbers and occupied cells are rejected)
- Scoreboard for the session using a structure and pointers
- Play again option

**Syllabus concepts used:** 2D arrays, 1D arrays and strings, loops, decision making, functions, pointers, structures.

## How to compile and run
```
gcc tictactoe.c -o tictactoe
./tictactoe          # on Windows: tictactoe.exe
```
Cells are numbered 1 to 9:
```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

## Files
| File | Description |
|------|-------------|
| `tictactoe.c` | Complete source code |
| `screenshots/` | Output screenshots |

## Team members
| Name | Work done |
|------|-----------|
| Lakshana K | Program design, board functions |
| Naveena M | Game logic, input handling, computer player, scoreboard |
| Nithyashree K M | Testing, report writing, GitHub repository |

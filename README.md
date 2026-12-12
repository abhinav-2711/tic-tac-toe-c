# Tic-Tac-Toe

A terminal Tic-Tac-Toe game in C. Play against a friend, or against the computer.

## Features

- Two-player mode and single-player mode against the computer
- The computer wins when it can, blocks your winning move, then prefers the centre, then a corner
- Rejects invalid input and squares that are already taken
- Play as many rounds as you like from the menu

## Concepts used

Arrays, functions, loops and conditions, `rand()` for random corner choice, and input validation.

## Build and run

```
gcc -Wall -Wextra -std=c99 -o tictactoe main.c
./tictactoe
```

On Windows, run `tictactoe.exe`.

## How to play

Squares are numbered 1 to 9, left to right and top to bottom:

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

X always goes first. Enter the number of the square you want.

## Possible improvements

- A perfect computer player using the minimax algorithm
- A scoreboard across rounds
- Choose whether to play as X or O

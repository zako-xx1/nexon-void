# Nexon Void – Game Hub in C

A console game hub written in C. One menu gives access to three classic games:

| # | Game | Built by |
|---|------|----------|
| 1 | Snake | Muhammad Zakwan (Leader) & Abdullah |
| 2 | Tic Tac Toe (vs Computer or 2 Players) | Bilal & Talha |
| 3 | 2048 | Usman & Elaf |
| 4 | Exit | – |

Every result is shown on the menu and saved to `nexon_void_results.txt`.

## Folders

```
Game1_Snake/snake.c              Snake (runs on its own)
Game2_TicTacToe/tic_tac_toe.c    Tic Tac Toe (runs on its own)
Game3_2048/game_2048.c           2048 (runs on its own)
Nexon_Void_Merged/nexon_void.c   Final program: menu + all 3 games
HOW_WE_MERGED.txt                How the three games were merged
```

## How to run

1. Open `Nexon_Void_Merged/nexon_void.c` in **Dev-C++** (Windows).
2. Press **F11** (Compile & Run).
3. Choose 1, 2, 3 or 4 from the menu.

Command line (MinGW): `gcc nexon_void.c -o nexon_void`

## Controls

| Game | Keys |
|------|------|
| Snake | W A S D or arrow keys, Q to quit |
| Tic Tac Toe | Type a box number 1–9 and press Enter |
| 2048 | W A S D then Enter, Q to quit |

## C concepts used

Arrays (1D and 2D), structures, union, enum, functions, pointers,
loops, switch, file handling (`fopen`, `fprintf`), random numbers
(`rand`, `srand`), and real-time keyboard input (`conio.h`, `windows.h`).

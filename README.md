# C Terminal Tetris

A classic Tetris game implementation in C for Linux/Unix terminals.

## Features

- **Classic Gameplay**: Full implementation of the 7 classic tetromino shapes (I, J, L, O, S, T, Z).
- **Terminal Graphics**: Colorful ASCII block rendering using ANSI escape codes.
- **Difficulty Selection**: Choose your preferred speed level (1-9) before starting the game.
- **Scoring System**: Classic scoring rules (100/300/500/800 points for 1-4 lines).
- **Controls**: Smooth non-blocking input handling.
- **Clean Code**: Simple and modular C structure.

## Requirements

- **OS**: Linux, macOS, or Windows with WSL (Windows Subsystem for Linux).
- **Compiler**: GCC.
- **Tools**: Make.

## Build & Run

1.  **Compile**:
    ```bash
    make
    ```

2.  **Run**:
    ```bash
    ./tetris
    ```

3.  **Clean**:
    ```bash
    make clean
    ```

## How to Play

### Start Game
1.  Run the game.
2.  Read the **Help Screen** and press any key.
3.  Select a **Difficulty Level** (1-9) by pressing the corresponding number key.

### Controls

| Key | Action |
| :--- | :--- |
| **W** | Rotate Piece |
| **A** | Move Left |
| **S** | Soft Drop (Accelerate) |
| **D** | Move Right |
| **Q** | Quit Game |

### Scoring
- **1 Line**: 100 points
- **2 Lines**: 300 points
- **3 Lines**: 500 points
- **4 Lines**: 800 points

## Project Structure

- `main.c`: Core game loop, input handling, rendering, and game logic.
- `tetris.h`: Data structures, global variables, and function prototypes.
- `Makefile`: Build configuration.
- `develop.md`: Development phases and requirements analysis.

## License

MIT License

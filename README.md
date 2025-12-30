# Simple Sudoku Solver
A lightweight and efficient Sudoku solver written in C. It uses a **recursive backtracking algorithm** to find solutions of every Sudoku.
 
## Features
- **File Input:** Reads grids from text files.
- **Performance:** Measures and displays execution time.
- **Visuals:** Formatted console output for better readability.

## How to Build
```bash
gcc -o sudoku-solver main.c
```
## Usage
```bash
./sudoku-solver grid.txt
```

## Input Format
The input file should be a 9x9 grid of integers, where 0 represents an empty cell. An example file is provided.


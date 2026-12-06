# Backtracking: N-Queens & Sudoku

Two classic constraint-satisfaction problems solved with backtracking, in C. Written during my CPGE MPI coursework (Lycée Montaigne, 2024–2025).

## N-Queens

Place N queens on an N×N board so that no two attack each other — one per row, backtracking as soon as a row runs out of safe columns.

```bash
make
./queens        # N=8 (default)
./queens 12
```

`is_safe` only checks rows *above* the current one (column, and both diagonals going up) — rows below are still empty, so there's nothing to check there yet.

Tested on N = 0 through 16: N=2 and N=3 correctly report no solution (there genuinely isn't one — trivial to prove by hand for N=3, and a known result for N=2), every other N up to 16 solves in a few milliseconds.

## Sudoku

The interesting part isn't the backtracking itself, it's the decomposition. Instead of the usual cell-by-cell approach (pick an empty cell, try every digit), this solver places one **digit** at a time across every row — structurally, nine runs of an N-Queens-style placement, one per digit 1–9. Row uniqueness comes for free (each digit is attempted at most once per row); only the column and 3×3 box need an explicit check.

```bash
make
./sudoku                                    # AI Escargot (see below)
./sudoku 8 0 0 0 2 0 0 0 4  0 0 1 0 0 0 0 0 0  ...   # 81 digits, row by row, 0 = blank
```

With no arguments it solves **AI Escargot** (Arto Inkala, 2006) — once marketed as the world's hardest Sudoku. Solved and verified valid (every row, column and 3×3 box a permutation of 1–9) in 2 ms.

## Complexity

Both are worst-case exponential — that's inherent to backtracking search, not a weakness of this implementation. What keeps them fast in practice is *how early* a branch gets pruned: `is_safe` / the column-and-box check reject a bad placement before any recursion happens, so most of the search tree is never built. That's the general lesson from these two: the same backtracking skeleton (try a value, recurse, undo on failure) solves very different constraint-satisfaction problems — the problem-specific part is entirely in what "safe" means.

## Layout

```
queens.c    N-Queens
sudoku.c    Sudoku (digit-by-digit placement)
Makefile    make / make clean
```

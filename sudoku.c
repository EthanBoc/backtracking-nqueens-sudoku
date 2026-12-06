#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* A 9x9 Sudoku solver with an unusual angle: instead of filling cells one
   at a time trying every digit, it fills one DIGIT at a time across every
   row - essentially running a small N-Queens-style placement nine times
   over, once per digit 1-9. Column and 3x3-box constraints are checked
   per digit; row constraints are enforced by construction, since each
   digit is only ever attempted once per row. */

void sudoku_print(int **grid) {
  for (int i = 0; i < 9; ++i) {
    for (int j = 0; j < 9; ++j) {
      if (j == 8)
        printf("%d\n", grid[i][j]);
      else if (j == 2 || j == 5)
        printf("%d  ||  ", grid[i][j]);
      else
        printf("%d | ", grid[i][j]);
    }
    if (i == 2 || i == 5) printf("========================================\n");
  }
}

int **sudoku_init(void) {
  int **grid = malloc(9 * sizeof(int *));
  assert(grid != NULL);
  for (int i = 0; i < 9; ++i) {
    grid[i] = malloc(9 * sizeof(int));
    assert(grid[i] != NULL);
    for (int j = 0; j < 9; ++j) grid[i][j] = 0;
  }
  return grid;
}

void sudoku_free(int **grid) {
  for (int i = 0; i < 9; ++i) free(grid[i]);
  free(grid);
}

/* True if `digit` can legally go at (row, col): not already in that
   column, and not already in that 3x3 box. (Not already in that row is
   guaranteed by the caller, see sudoku_try_digit_on_row.) */
bool is_safe(int **grid, int row, int col, int digit) {
  for (int i = 0; i < 9; ++i)
    if (grid[i][col] == digit) return false;

  int box_row = (row / 3) * 3;
  int box_col = (col / 3) * 3;
  for (int i = box_row; i < box_row + 3; ++i)
    for (int j = box_col; j < box_col + 3; ++j)
      if (grid[i][j] == digit) return false;

  return true;
}

bool digit_already_in_row(int **grid, int row, int digit) {
  for (int col = 0; col < 9; ++col)
    if (grid[row][col] == digit) return true;
  return false;
}

/* Places `digit` somewhere in `row` (if it isn't there already), then
   recurses to the next row; once all 9 rows are done for this digit, moves
   on to digit + 1. Digit 10 means every digit has been placed: done. */
bool sudoku_try_digit_on_row(int **grid, int row, int digit) {
  if (digit == 10) return true;
  if (row == 9) return sudoku_try_digit_on_row(grid, 0, digit + 1);

  if (digit_already_in_row(grid, row, digit))
    return sudoku_try_digit_on_row(grid, row + 1, digit);

  for (int col = 0; col < 9; ++col) {
    if (is_safe(grid, row, col, digit) && grid[row][col] == 0) {
      grid[row][col] = digit;

      if (sudoku_try_digit_on_row(grid, row + 1, digit)) return true;

      grid[row][col] = 0;  // backtrack
    }
  }

  return false;
}

void solve(int **grid) {
  if (sudoku_try_digit_on_row(grid, 0, 1))
    sudoku_print(grid);
  else
    printf("No solution found\n");
}

int **sudoku_from_args(char *argv[]) {
  int **grid = sudoku_init();
  for (int i = 1; i < 82; ++i) grid[(i - 1) / 9][(i - 1) % 9] = atoi(argv[i]);
  return grid;
}

/* AI Escargot, once billed as the world's hardest Sudoku (Arto Inkala,
   2006) - used when the program is run with no arguments. */
int **sudoku_default(void) {
  int values[81] = {1, 0, 0, 0, 0, 7, 0, 9, 0, 0, 3, 0, 0, 2, 0, 0, 0, 8, 0, 0, 9, 6, 0,
                     0, 5, 0, 0, 0, 0, 5, 3, 0, 0, 9, 0, 0, 0, 1, 0, 0, 8, 0, 0, 0, 2, 6,
                     0, 0, 0, 0, 4, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 1, 0, 0, 4, 0, 0, 0, 0,
                     0, 0, 7, 0, 0, 7, 0, 0, 0, 3, 0, 0};
  int **grid = sudoku_init();
  for (int i = 0; i < 81; ++i) grid[i / 9][i % 9] = values[i];
  return grid;
}

int main(int argc, char *argv[]) {
  int **grid = (argc == 82) ? sudoku_from_args(argv) : sudoku_default();

  if (argc != 82 && argc != 1) {
    fprintf(stderr, "usage: %s [81 digits, row by row, 0 for blank]\n", argv[0]);
    sudoku_free(grid);
    return 1;
  }

  printf("Initial grid:\n");
  sudoku_print(grid);
  printf("\nSolution:\n");
  solve(grid);

  sudoku_free(grid);
  return 0;
}

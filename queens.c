#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* Classic N-Queens: place N queens on an N x N board so that no two attack
   each other, one queen per row, backtracking as soon as a row has no safe
   column left. */

void queens_print(char **board, int n) {
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      printf("%c", board[i][j]);
      if (j < n - 1) printf(" | ");
    }
    printf("\n");
    if (i < n - 1) printf("__________________________________\n");
  }
  printf("\n\n");
}

char **queens_init(int n) {
  char **board = malloc(n * sizeof(char *));
  assert(board != NULL);

  for (int i = 0; i < n; ++i) {
    board[i] = malloc(n * sizeof(char));
    assert(board[i] != NULL);
    for (int j = 0; j < n; ++j) board[i][j] = '.';
  }

  return board;
}

void queens_free(char **board, int n) {
  for (int i = 0; i < n; ++i) free(board[i]);
  free(board);
}

/* Column and both diagonals only need checking against rows above the
   current one, since rows below are still empty. */
bool is_safe(char **board, int n, int row, int col) {
  for (int i = 0; i < row; ++i)
    if (board[i][col] == '*') return false;

  for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; --i, --j)
    if (board[i][j] == '*') return false;

  for (int i = row - 1, j = col + 1; i >= 0 && j < n; --i, ++j)
    if (board[i][j] == '*') return false;

  return true;
}

/* Tries every column of `row`, recurses to the next row on success,
   backtracks (clears the cell) if that recursive call finds no solution. */
bool queens_place_row(char **board, int n, int row) {
  if (row == n) return true;

  for (int col = 0; col < n; ++col) {
    if (is_safe(board, n, row, col)) {
      board[row][col] = '*';

      if (queens_place_row(board, n, row + 1)) return true;

      board[row][col] = '.';  // backtrack
    }
  }

  return false;
}

void solve(char **board, int n) {
  if (queens_place_row(board, n, 0))
    queens_print(board, n);
  else
    printf("No solution found\n");
}

int main(int argc, char **argv) {
  int n = argc > 1 ? atoi(argv[1]) : 8;
  if (n <= 0) {
    fprintf(stderr, "usage: %s [n]  (n > 0, default 8)\n", argv[0]);
    return 1;
  }

  char **board = queens_init(n);

  printf("N = %d\n\n", n);
  solve(board, n);

  queens_free(board, n);
  return 0;
}

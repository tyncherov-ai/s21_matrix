#include "../s21_matrix.h"

void s21_initialize_matrix(matrix_t *A, double start_value,
                           double iteration_step) {
  if (A != NULL && A->matrix != NULL) {
    double value = start_value;
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        A->matrix[i][j] = value;
        value += iteration_step;
      }
    }
  }
}

void print_matrix(matrix_t *A) {
  printf("Matrix (%d rows, %d columns):\n", A->rows, A->columns);
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      printf("%8.2f ", A->matrix[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

void get_minor_matrix(matrix_t *A, int row_to_skip, int col_to_skip,
                      matrix_t *minor) {
  int minor_row = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i == row_to_skip) continue;

    int minor_col = 0;
    for (int j = 0; j < A->columns; j++) {
      if (j == col_to_skip) continue;

      minor->matrix[minor_row][minor_col] = A->matrix[i][j];
      minor_col++;
    }
    minor_row++;
  }
}

int is_valid_matrix_struct(matrix_t *A) {
  if (A == NULL || A->matrix == NULL || A->rows <= 0 || A->columns <= 0) {
    return 0;
  }
  return 1;
}
#include "s21_matrix.h"

int s21_determinant(matrix_t *A, double *result) {
  s21_matrix_result status = OK;
  if (!is_valid_matrix_struct(A) || result == NULL) {
    status = INCORRECT_MATRIX_ERROR;
  } else if (A->rows != A->columns) {
    status = CALCULATION_ERROR;
  } else {
    int size = A->rows;
    if (size == 1) {
      *result = A->matrix[0][0];
    } else if (size == 2) {
      *result =
          A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
    } else {
      double det = 0.0;
      for (int i = 0; i < size; i++) {
        matrix_t minor;
        if (s21_create_matrix(size - 1, size - 1, &minor) == OK) {
          get_minor_matrix(A, 0, i, &minor);

          double minor_det;

          s21_determinant(&minor, &minor_det);

          double sign = (i % 2 == 0) ? 1.0 : -1.0;
          det += sign * A->matrix[0][i] * minor_det;

          s21_remove_matrix(&minor);
        } else {
          status = CALCULATION_ERROR;
          det = 0.0;
          break;
        }
      }
      if (status == OK) {
        *result = det;
      }
    }
  }
  return status;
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
#include "s21_matrix.h"

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int status = SUCCESS;

  if (!is_valid_matrix_struct(A) || !is_valid_matrix_struct(B)) {
    status = FAILURE;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    status = FAILURE;
  } else {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        if (fabs(A->matrix[i][j] - B->matrix[i][j]) > 1e-7) {
          status = FAILURE;
          break;
        }
      }
    }
  }

  return status;
}

int is_valid_matrix_struct(matrix_t *A) {
  if (A == NULL || A->matrix == NULL || A->rows <= 0 || A->columns <= 0) {
    return 0;
  }
  return 1;
}
#include "../s21_matrix.h"

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  s21_matrix_result status = OK;
  if (!is_valid_matrix_struct(A) || !is_valid_matrix_struct(B)) {
    status = INCORRECT_MATRIX_ERROR;
  } else if ((A->rows != B->rows || A->columns != B->columns) &&
             (A->rows != B->rows || A->columns != B->columns)) {
    status = CALCULATION_ERROR;
  } else {
    status = s21_create_matrix(A->rows, A->columns, result);

    if (status == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
          if (!isfinite(result->matrix[i][j])) {
            status = CALCULATION_ERROR;
          }
        }
      }
    } else {
      status = CALCULATION_ERROR;
    }
  }
  return status;
}
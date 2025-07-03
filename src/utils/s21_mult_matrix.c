#include "../s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  s21_matrix_result status = OK;

  if (!is_valid_matrix_struct(A) || !is_valid_matrix_struct(B) ||
      result == NULL) {
    status = INCORRECT_MATRIX_ERROR;

  } else if (A->columns != B->rows) {
    status = CALCULATION_ERROR;
  } else {
    matrix_t temp;
    status = s21_create_matrix(A->rows, B->columns, &temp);

    if (status == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->columns; j++) {
          for (int k = 0; k < A->columns; k++) {
            temp.matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
            if (!isfinite(temp.matrix[i][j])) {
              status = CALCULATION_ERROR;
            }
          }
        }
      }

      s21_remove_matrix(result);
      *result = temp;
    } else {
      status = CALCULATION_ERROR;
    }
  }
  return status;
}
#include "../s21_matrix.h"

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  s21_matrix_result status = OK;
  if (!is_valid_matrix_struct(A) || result == NULL) {
    status = INCORRECT_MATRIX_ERROR;
  } else if (!isfinite(number)) {
    status = CALCULATION_ERROR;
  } else {
    status = s21_create_matrix(A->rows, A->columns, result);

    if (status == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] * number;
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
#include "../s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
  s21_matrix_result status = OK;

  if (!is_valid_matrix_struct(A) || result == NULL) {
    status = INCORRECT_MATRIX_ERROR;
  } else {
    status = s21_create_matrix(A->columns, A->rows, result);

    if (status == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[j][i] = A->matrix[i][j];
        }
      }
    } else {
      status = CALCULATION_ERROR;
    }
  }

  return status;
}
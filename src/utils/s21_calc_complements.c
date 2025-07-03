#include "../s21_matrix.h"

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  s21_matrix_result status = OK;
  if (!is_valid_matrix_struct(A) || result == NULL) {
    status = INCORRECT_MATRIX_ERROR;
  } else if (A->rows != A->columns) {
    status = CALCULATION_ERROR;
  } else if (A->rows == 1) {
    status = CALCULATION_ERROR;
  } else {
    status = s21_create_matrix(A->rows, A->columns, result);
    if (status == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          matrix_t minor;
          if (s21_create_matrix(A->rows - 1, A->columns - 1, &minor) == OK) {
            get_minor_matrix(A, i, j, &minor);

            double minor_det;
            s21_determinant(&minor, &minor_det);

            double sign = ((i + j) % 2 == 0) ? 1.0 : -1.0;
            result->matrix[i][j] = sign * minor_det;

            s21_remove_matrix(&minor);
          }
        }
      }
    } else {
      status = CALCULATION_ERROR;
    }
  }
  return status;
}
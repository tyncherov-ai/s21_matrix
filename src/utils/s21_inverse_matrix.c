#include <math.h>

#include "../s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  s21_matrix_result status = OK;

  if (!is_valid_matrix_struct(A) || result == NULL) {
    status = INCORRECT_MATRIX_ERROR;
  } else if (A->rows != A->columns) {
    status = CALCULATION_ERROR;
  } else {
    double det = 0.0;
    status = s21_determinant(A, &det);

    if (status == OK) {
      if (fabs(det) < 1e-7) {
        status = CALCULATION_ERROR;
      } else {
        matrix_t complements_matrix;
        status = s21_calc_complements(A, &complements_matrix);

        if (status == OK) {
          matrix_t transposed_matrix;
          status = s21_transpose(&complements_matrix, &transposed_matrix);

          if (status == OK) {
            double multiplier = 1.0 / det;
            status = s21_mult_number(&transposed_matrix, multiplier, result);
          }

          s21_remove_matrix(&transposed_matrix);
        }

        s21_remove_matrix(&complements_matrix);
      }
    }
  }

  if (status != OK && result != NULL) {
    s21_remove_matrix(result);
  }

  return status;
}
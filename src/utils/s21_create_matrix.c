#include "../s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (result == NULL) {
    return INCORRECT_MATRIX_ERROR;
  }
  s21_matrix_result status = OK;
  if (rows < 1 || columns < 1) {
    status = INCORRECT_MATRIX_ERROR;
  } else {
    result->rows = rows;
    result->columns = columns;
    result->matrix = calloc(rows, sizeof(double *));
    if (result->matrix == NULL)
      status = INCORRECT_MATRIX_ERROR;
    else {
      for (int i = 0; i < rows && status == OK; i++) {
        result->matrix[i] = (double *)calloc(columns, sizeof(double));
        if (result->matrix[i] == NULL) {
          status = INCORRECT_MATRIX_ERROR;
          for (int j = 0; j < i; j++) {
            free(result->matrix[j]);
          }
          free(result->matrix);
        }
      }
    }
  }

  if (status != OK) {
    result->matrix = NULL;
    result->rows = 0;
    result->columns = 0;
  }

  return status;
}
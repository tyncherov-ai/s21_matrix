#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result)
{
    s21_matrix_result status = OK;
    if (rows < 1 || columns < 1 || result == NULL)
    {
        status = INCORRECT_MATRIX_ERROR;
    }
    else
    {
        result->rows = rows;
        result->columns = columns;
        result->matrix = calloc(rows, sizeof(double *));
        if (result->matrix == NULL)
        {
            status = INCORRECT_MATRIX_ERROR;
        }
        else
        {
            for (int i = 0; i < rows; i++)
            {
                result->matrix[i] = (double *)calloc(columns, sizeof(double));
            }
        }
    }

    return status;
}
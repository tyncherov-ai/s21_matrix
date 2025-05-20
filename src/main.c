#include <stdio.h>
#include "s21_matrix.h"

void print_matrix(matrix_t *A)
{
    if (A == NULL || A->matrix == NULL)
    {
        printf("Matrix is NULL or not initialized.\n");
        return;
    }
    if (A->rows <= 0 || A->columns <= 0)
    {
        printf("Matrix has invalid dimensions (rows: %d, columns: %d).\n", A->rows, A->columns);
        return;
    }

    printf("Matrix (%d rows, %d columns):\n", A->rows, A->columns);
    for (int i = 0; i < A->rows; i++)
    {
        for (int j = 0; j < A->columns; j++)
        {
            printf("%8.2f ", A->matrix[i][j]); // Выводим с 2 знаками после запятой, ширина поля 8
        }
        printf("\n"); // Новая строка после каждой строки матрицы
    }
    printf("\n"); // Дополнительная пустая строка для лучшей читаемости
}

int main()
{
    matrix_t a;
    matrix_t b;

    s21_create_matrix(5, 8, &a);
    s21_create_matrix(5, 8, &b);
    a.matrix[3][4] = 1.0;
    int res = s21_eq_matrix(&a, &b);
    printf("Matrix equality result: %d\n", res);
    // s21_remove_matrix(&a);
    // print_matrix(&a);

    return 0;
}
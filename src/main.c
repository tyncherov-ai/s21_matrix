#include <stdio.h>

#include "s21_matrix.h"

void print_matrix(matrix_t *A) {
  printf("Matrix (%d rows, %d columns):\n", A->rows, A->columns);
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      printf(
          "%8.2f ",
          A->matrix[i][j]);  // Выводим с 2 знаками после запятой, ширина поля 8
    }
    printf("\n");  // Новая строка после каждой строки матрицы
  }
  printf("\n");  // Дополнительная пустая строка для лучшей читаемости
}

int main() {
  matrix_t A;
  matrix_t B;
  matrix_t res;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 5;
  A.matrix[0][2] = 7;
  A.matrix[1][0] = 6;
  A.matrix[1][1] = 3;
  A.matrix[1][2] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = -2;
  A.matrix[2][2] = -3;

  s21_create_matrix(3, 2, &B);
  B.matrix[0][0] = 7;
  B.matrix[0][1] = 8;
  B.matrix[1][0] = 9;
  B.matrix[1][1] = 10;
  B.matrix[2][0] = 11;
  B.matrix[2][1] = 12;

  // s21_mult_matrix(&A, &B, &res);
  s21_inverse_matrix(&A, &res);

  //  int res = s21_eq_matrix(&a, &b);
  //  printf("Matrix equality result: %d\n", res);
  // s21_remove_matrix(&a);
  // s21_remove_matrix(&a);

  print_matrix(&A);
  print_matrix(&res);
  // printf("Determinant: %.2f\n", res);

  return 0;
}
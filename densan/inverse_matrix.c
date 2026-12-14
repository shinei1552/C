#include <stdio.h>
#include <stdlib.h>

#define N 3

void print_matrix(double A[N][N]) {
  int i, j;

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      printf("%6.2f ", A[i][j]);
    }
    printf("\n");
  }
}

void transpose_matrix(double A[N][N], double At[N][N]) {
  int i, j;

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      At[i][j] = A[j][i];
    }
  }
}

double determinant(double A[N][N]) {
  double det = 0;
  int i, j, k;

  for (i = 0; i < N; i++) {
    det += A[0][i] * cofactor(A, 0, i);
  }

  return det;
}

double cofactor(double A[N][N], int i, int j) {
  double det = 0;
  int k, l;

  for (k = 0; k < N; k++) {
    if (k == i) continue;
    for (l = 0; l < N; l++) {
      if (l == j) continue;
      det += A[k][l] * (
          (i < k) ? -1 : 1
        ) * cofactor(A, k, l);
    }
  }

  return det;
}

void inverse_matrix(double A[N][N], double inv[N][N]) {
  double det = determinant(A);
  int i, j;

  if (det == 0) {
    printf("行列は逆行列を持ちません。\n");
    return;
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      inv[i][j] = (
          (i < j) ? -1 : 1
        ) * cofactor(A, j, i) / det;
    }
  }
}

int main() {
  double A[N][N], At[N][N], inv[N][N];
  int i, j;

  printf("行列 A の要素を入力してください。\n");
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      scanf("%lf", &A[i][j]);
    }
  }

  // 行列 A が正方行列であることを確認
  if (N != A[0][0]) {
    printf("行列 A は正方行列ではありません。\n");
    return 1;
  }

  printf("行列 A:\n");
  print_matrix(A);

  transpose_matrix(A, At);

  printf("転置行列 At:\n");
  print_matrix(At);

  inverse_matrix(A, inv);

  printf("逆行列 inv:\n");
  print_matrix(inv);

  return 0;
}

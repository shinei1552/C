#include <stdio.h>

#difin N 3
#difin M 3

int main(){
int matrix[N][M]
int data[N][M]
  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", data[i][j]);

      data[j][i] = matrix[i][j];
    }
    printf("\n");
  }
}

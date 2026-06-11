void colmajor_matmul(int* A, int* B, int* C, int M, int N, int K)
{
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      int sum = 0;
      for (int k = 0; k < K; k++) {
        sum += A[k * M + i] * B[j * K + k];
      }
      C[j * M + i] = sum;
    }
  }
}

void multi_stmt_matmul(int* A, int* B, int* C, int* temp, int* result,
                       int M, int N, int K, int L)
{
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < K; j++) {
      int sum = 0;
      for (int k = 0; k < N; k++) {
        sum += A[i * N + k] * B[k * K + j];
      }
      temp[i * K + j] = sum;
    }
  }

  for (int i = 0; i < M; i++) {
    for (int j = 0; j < L; j++) {
      int sum = 0;
      for (int k = 0; k < K; k++) {
        sum += temp[i * K + k] * C[k * L + j];
      }
      result[i * L + j] = sum;
    }
  }
}

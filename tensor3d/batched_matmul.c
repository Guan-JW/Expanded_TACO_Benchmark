void batched_matmul(int* A, int* B, int* C,
                    int batch, int M, int N, int K)
{
  for (int b = 0; b < batch; b++) {
    for (int i = 0; i < M; i++) {
      for (int j = 0; j < N; j++) {
        int sum = 0;
        for (int k = 0; k < K; k++) {
          sum += A[b * M * K + i * K + k] * B[b * K * N + k * N + j];
        }
        C[b * M * N + i * N + j] = sum;
      }
    }
  }
}

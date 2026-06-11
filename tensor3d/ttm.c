void ttm(int* A, int* B, int* C,
         int I, int J, int K, int L)
{
  for (int i = 0; i < I; i++) {
    for (int j = 0; j < J; j++) {
      for (int l = 0; l < L; l++) {
        int sum = 0;
        for (int k = 0; k < K; k++) {
          sum += A[i * J * K + j * K + k] * B[k * L + l];
        }
        C[i * J * L + j * L + l] = sum;
      }
    }
  }
}

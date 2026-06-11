void mttkrp(int* B, int* C, int* D, int* A,
            int I, int J, int K, int L)
{
  for (int i = 0; i < I; i++) {
    for (int j = 0; j < J; j++) {
      int sum = 0;
      for (int k = 0; k < K; k++) {
        for (int l = 0; l < L; l++) {
          sum += B[i * K * L + k * L + l] * D[l * J + j] * C[k * J + j];
        }
      }
      A[i * J + j] = sum;
    }
  }
}

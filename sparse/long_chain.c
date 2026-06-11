void long_chain(int* A, int* B, int* C, int* D, int* E,
                int* T1, int* T2,
                int I, int J, int K, int L, int P)
{
  for (int i = 0; i < I; i++) {
    for (int l = 0; l < L; l++) {
      int sum = 0;
      for (int j = 0; j < J; j++) {
        sum += A[i * J + j] * B[j * L + l];
      }
      T1[i * L + l] = sum;
    }
  }

  for (int i = 0; i < I; i++) {
    for (int p = 0; p < P; p++) {
      int sum = 0;
      for (int l = 0; l < L; l++) {
        sum += T1[i * L + l] * C[l * P + p];
      }
      T2[i * P + p] = sum;
    }
  }

  for (int i = 0; i < I; i++) {
    for (int k = 0; k < K; k++) {
      int sum = 0;
      for (int p = 0; p < P; p++) {
        sum += T2[i * P + p] * D[p * K + k];
      }
      E[i * K + k] = sum;
    }
  }
}

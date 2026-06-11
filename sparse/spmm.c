void spmm(int* A_vals, int* A_col, int* A_row_ptr,
          int* B, int* C, int M, int K, int N, int nnz)
{
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      int sum = 0;
      for (int p = A_row_ptr[i]; p < A_row_ptr[i + 1]; p++) {
        int k = A_col[p];
        sum += A_vals[p] * B[k * N + j];
      }
      C[i * N + j] = sum;
    }
  }
}

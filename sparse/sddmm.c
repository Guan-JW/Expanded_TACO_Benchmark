void sddmm(int* B_vals, int* B_col, int* B_row_ptr,
           int* C, int* D, int* A_vals,
           int M, int K, int N, int nnz)
{
  for (int i = 0; i < M; i++) {
    for (int p = B_row_ptr[i]; p < B_row_ptr[i + 1]; p++) {
      int j = B_col[p];
      int sum = 0;
      for (int k = 0; k < K; k++) {
        sum += C[i * K + k] * D[k * N + j];
      }
      A_vals[p] = B_vals[p] * sum;
    }
  }
}

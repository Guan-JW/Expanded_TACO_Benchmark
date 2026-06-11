void mixed_format(int* A_vals, int* A_col, int* A_row_ptr,
                  int* B_vals, int* B_row, int* B_col_ptr,
                  int* C, int M, int K, int N,
                  int nnz_A, int nnz_B)
{
  for (int i = 0; i < M * N; i++) {
    C[i] = 0;
  }
  for (int i = 0; i < M; i++) {
    for (int pa = A_row_ptr[i]; pa < A_row_ptr[i + 1]; pa++) {
      int k = A_col[pa];
      for (int pb = B_col_ptr[k]; pb < B_col_ptr[k + 1]; pb++) {
        int j = B_row[pb];
        C[i * N + j] += A_vals[pa] * B_vals[pb];
      }
    }
  }
}

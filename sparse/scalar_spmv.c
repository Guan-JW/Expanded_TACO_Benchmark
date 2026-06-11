void scalar_spmv(int alpha, int* A_vals, int* A_col, int* A_row_ptr,
                 int* x, int beta, int* z, int* y, int M, int N, int nnz)
{
  for (int i = 0; i < M; i++) {
    int sum = 0;
    for (int p = A_row_ptr[i]; p < A_row_ptr[i + 1]; p++) {
      sum += A_vals[p] * x[A_col[p]];
    }
    y[i] = alpha * sum + beta * z[i];
  }
}

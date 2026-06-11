void matvec_bias(int m, int n, int* a, int* x, int* b, int* y)
{
  for (int i = 0; i < m; ++i) {
    int sum = b[i];
    for (int j = 0; j < n; ++j) {
      sum += a[i * n + j] * x[j];
    }
    y[i] = sum;
  }
}

void syr(int alpha, int* x, int* a, int* out, int n)
{
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      out[i * n + j] = a[i * n + j] + alpha * x[i] * x[j];
    }
  }
}

void correlation_small(int n, int l, int* x, int* y, int* out)
{
  for (int lag = 0; lag < l; ++lag) {
    int sum = 0;
    for (int i = 0; i + lag < n; ++i) {
      sum += x[i] * y[i + lag];
    }
    out[lag] = sum;
  }
}

void fir_unrolled_ref(int n, int t, int* x, int* h, int* y)
{
  for (int i = 0; i < n; ++i) {
    int sum = 0;
    for (int k = 0; k < t; ++k) {
      int idx = i - k;
      if (idx >= 0) {
        sum += x[idx] * h[k];
      }
    }
    y[i] = sum;
  }
}

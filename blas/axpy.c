void axpy(int alpha, int* x, int* y, int* out, int n)
{
  for (int i = 0; i < n; ++i) {
    out[i] = alpha * x[i] + y[i];
  }
}

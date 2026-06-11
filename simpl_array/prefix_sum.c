void prefix_sum(int* x, int* y, int n)
{
  int run = 0;
  for (int i = 0; i < n; ++i) {
    run += x[i];
    y[i] = run;
  }
}

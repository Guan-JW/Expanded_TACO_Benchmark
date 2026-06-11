int sum_weighted_squares(int* a, int* w, int n)
{
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    sum += w[i] * a[i] * a[i];
  }
  return sum;
}

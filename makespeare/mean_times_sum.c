int mean_times_sum(int* arr, int n)
{
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    sum += arr[i];
  }
  int mean = sum / n;
  return mean * sum;
}

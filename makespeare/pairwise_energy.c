int pairwise_energy(int* arr, int n)
{
  int sum = 0;
  for (int i = 0; i + 1 < n; ++i) {
    sum += arr[i] * arr[i + 1];
  }
  return sum;
}

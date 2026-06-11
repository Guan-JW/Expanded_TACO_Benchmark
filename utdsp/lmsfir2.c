void lmsfir2(
    int NTAPS, int* input, int* output, int* expected,
    int* coefficient, int gain, int sum, int error)
{
  
  for (int i = 0; i < NTAPS; ++i) {
    coefficient[i] += input[i] * error;
  }
}

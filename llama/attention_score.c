void attention_score(float* q, float* k, float* s, int t, int d)
{
  for (int i = 0; i < t; ++i) {
    for (int j = 0; j < t; ++j) {
      float sum = 0.0f;
      for (int p = 0; p < d; ++p) {
        sum += q[i * d + p] * k[j * d + p];
      }
      s[i * t + j] = sum;
    }
  }
}

float rmsnorm(float* input, int size) {
    float ss = 0.0;
    for (int i = 0; i < size; i++)
        ss += input[i] * input[i];
    return ss;
}

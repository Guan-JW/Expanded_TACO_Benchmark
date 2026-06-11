float softmax2(float* output, int max_pos) {
    float sum = 0.0;
    for (int i = 0; i < max_pos; i++) {
        sum += output[i];
    }
    return sum;
}

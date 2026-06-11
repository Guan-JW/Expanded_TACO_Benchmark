#include <stdlib.h>

float* softmax3(float* unnormalized_output, int max_pos, float sum) {
    float* output = (float*)malloc(max_pos * sizeof(float));
    for (int i = 0; i < max_pos; i++) {
        output[i] = unnormalized_output[i] / sum;
    }
    return output;
}

#include <stdlib.h>


float* softmax1(float* input, int max_pos, float max_val) {
    float* output = (float*)malloc(max_pos * sizeof(float));
    for (int i = 0; i < max_pos; i++) {
        float cur = input[i] - max_val;
        output[i] = cur;
    }
    return output;
}

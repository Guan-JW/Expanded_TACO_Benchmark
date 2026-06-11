#include <stdlib.h>

float* transformer_part4(float* input1, float* input2, int hidden_dim) {
    float* output = (float*)malloc(hidden_dim * sizeof(float));
    for (int i = 0; i < hidden_dim; i++) {
        output[i] = input1[i] * input2[i];
    }
    return output;
}

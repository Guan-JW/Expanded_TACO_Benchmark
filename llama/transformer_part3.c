#include <stdlib.h>

float* transformer_part3(float* input, int hidden_dim) {
    float* output = (float*)malloc(hidden_dim * sizeof(float));
    for (int i = 0; i < hidden_dim; i++) {
        float curr = input[i] * (1.0 / (1.0 - input[i]));
        output[i] = curr;
    }
    return output;
}

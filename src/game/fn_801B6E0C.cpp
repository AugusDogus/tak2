// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_801B6E0C(F32 *matrix, F32 *values, int size) {
    int i;
    int j;
    int row;
    float sum;

    for (i = 1; i < size; i++) {
        int n2 = size + size;
        sum = values[0] * matrix[i];
        for (j = 1; j < i; j++) {
            sum += values[j] * matrix[((j * (n2 - 2 - (j - 1))) >> 1) + i];
        }
        values[i] = values[i] - sum;
    }
    for (i = size - 1; i >= 0; i--) {
        int n3 = size << 1;
        sum = 0.0f;
        row = (i * (n3 - i - 1)) >> 1;
        for (j = i + 1; j < size; j++) {
            sum += matrix[row + j] * values[j];
        }
        values[i] = values[i] / matrix[row + i] - sum;
    }
}
}

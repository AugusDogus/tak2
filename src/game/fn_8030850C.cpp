// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
float fn_8018D35C(float);
}
// Split a*b into the cell index (floor), the index of the cell offset by lbl_8038B680, and the fraction in the cell.
extern "C" void fn_8030850C(S32 *a, S32 *b, F32 *c, float x, float y) {
    float t = x * y;
    float fa = fn_8018D35C(t);
    float k = 1.0f;
    *a = (int)fa;
    *b = (int)fn_8018D35C(t + k);
    *c = t - (float)*a;
}

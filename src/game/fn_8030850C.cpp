// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
float floorf(float);
}
// Split a*b into the cell index (floor), the index of the cell offset by lbl_8038B680, and the fraction in the cell.
extern "C" void WaterMesh__SplitGridCoord(S32 *a, S32 *b, F32 *c, float x, float y) {
    float t = x * y;
    float fa = floorf(t);
    float k = 1.0f;
    *a = (int)fa;
    *b = (int)floorf(t + k);
    *c = t - (float)*a;
}

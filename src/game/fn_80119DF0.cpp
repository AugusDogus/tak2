// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float atan2f(float, float);
extern F32 lbl_80406F68;

float Avatar__GetInputAngleRadians(float x, float y) {
    float a = -x;
    float r;
    if (y == 0.0f) {
        if (a == 0.0f) {
            r = 0.0f;
        } else if (!(a <= 0.0f)) {
            r = lbl_80406F68 * 0.5f;
        } else {
            r = -lbl_80406F68 * 0.5f;
        }
    } else {
        r = atan2f(a, y);
    }
    return r;
}
}

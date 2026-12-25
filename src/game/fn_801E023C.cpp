// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float ts_PopFloat(void *, int);
float atan2f(float, float);
void ts_PushFloat(void *, int, float);
extern F32 lbl_80406F68;
void GetYAngle(void *arg0, int arg1) {
    float a;
    float b;
    float c;
    float d;
    float dx;
    float dz;
    float angle;
    float zero;
    a = ts_PopFloat(arg0, arg1);
    b = ts_PopFloat(arg0, arg1);
    c = ts_PopFloat(arg0, arg1);
    d = ts_PopFloat(arg0, arg1);
    zero = 0.0f;
    dx = b - d;
    dz = a - c;
    if (dz == zero) {
        if (dx == zero) {
            angle = zero;
        } else if (!(dx <= zero)) {
            angle = lbl_80406F68 * 0.5f;
        } else {
            angle = -lbl_80406F68 * 0.5f;
        }
    } else {
        angle = atan2f(dx, dz);
    }
    ts_PushFloat(arg0, arg1, angle);
}
}

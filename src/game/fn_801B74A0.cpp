// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    F32 x;
    F32 y;
    F32 z;
} Point;
extern const F32 lbl_80406F88;
float sinf(float angle);
float cosf(float angle);
}
extern "C" void MathUtil__OffsetPointXZByAngle(float angle, float distance, Point *src, Point *dst) {
    float rad = angle * lbl_80406F88;
    float s = sinf(rad);
    float c = cosf(rad);
    dst->x = src->x + distance * s;
    dst->z = src->z + distance * c;
}

// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    F32 x;
    F32 y;
    F32 z;
} Point;
extern const F32 lbl_80406F88;
float fn_8018D424(float angle);
float fn_8018D25C(float angle);
}
extern "C" void fn_801B74A0(float angle, float distance, Point *src, Point *dst) {
    float rad = angle * lbl_80406F88;
    float s = fn_8018D424(rad);
    float c = fn_8018D25C(rad);
    dst->x = src->x + distance * s;
    dst->z = src->z + distance * c;
}

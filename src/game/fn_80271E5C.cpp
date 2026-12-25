// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    char pad[0x1C0];
    S32 w1C0;
    char pad1C4[4];
    GP(void) p1C8;
    S8 b1CC;
    char pad1CD[3];
    S32 w1D0;
} G;
extern GP(G) lbl_80406068;
int AABB__OverlapsSphereBounds(void*, void*);
int fn_80270DF8(void*, void*, int, int);
}
extern "C" int Frustum__TestSphereCurrent(void *arg0, int arg1) {
    int ov;
    int cl;
    int result;
    if (arg1 != 0) {
        lbl_80406068->b1CC = 1;
        lbl_80406068->w1D0 = 0;
        lbl_80406068->p1C8 = (void*)((char*)lbl_80406068 + 0x1A8);
    } else {
        lbl_80406068->b1CC = arg1;
        lbl_80406068->p1C8 = (void*)((char*)lbl_80406068 + 0x190);
        lbl_80406068->w1D0 = lbl_80406068->w1C0;
    }
    ov = AABB__OverlapsSphereBounds(lbl_80406068->p1C8, arg0);
    result = 0;
    if (ov != 0) {
        cl = fn_80270DF8(lbl_80406068, arg0, 0, 0);
        result = 1;
        if (cl == 0) {
            result = 0;
        }
    }
    return result;
}

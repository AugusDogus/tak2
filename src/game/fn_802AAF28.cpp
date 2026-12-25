// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct { char pad[32]; S32 w32; char pad2[20]; S32 f56; } Aux;
typedef struct {
    char pad[8];
    U8 b8;
    U8 b9;
    char pad2[18];
    GP(Aux) aux;
    char pad3[16];
    GP(S32) vals;
    GP(U8) tags;
    GP(S32) table;
} Thread;
typedef struct { char pad[240]; GP(Thread) threads[1]; } AnimState;

int fn_802AAF28(AnimState *script, int idx, S32 *pc) {
    Thread *t = script->threads[idx];
    unsigned char b;
    S32 *vals;
    unsigned char tag;
    int i4;

    if (t != 0 && t->aux->f56 != 0) {
        *pc += 4;
    }
    b = t->b8;
    vals = t->vals;
    tag = t->tags[(signed char)b];
    i4 = (signed char)b * 4;
    if (tag == 1) {
        int v = *(S32 *)((char *)vals + i4);
        if (v < 0) {
            v = -v;
            *(S32 *)((char *)vals + i4) = v;
        }
        t->tags[(signed char)t->b8] = tag;
    } else {
        float fv = *(F32 *)((char *)vals + i4);
        if (!(fv >= 0.0f)) {
            *(F32 *)((char *)vals + i4) = -fv;
        }
        t->tags[(signed char)t->b8] = 2;
    }
    return 0;
}
}

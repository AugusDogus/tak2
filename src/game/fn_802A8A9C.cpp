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

int AnimScript__OpPick(AnimState *script, int idx, S32 *pc) {
    Thread *t = script->threads[idx];
    unsigned char b;
    int v;
    unsigned char tb;
    F32 *d;
    unsigned char *e;

    if (t != 0 && t->aux->f56 != 0) {
        *pc += 4;
    }
    b = t->b8;
    t->b8 = b - 1;
    v = t->vals[(signed char)b];
    d = (F32 *)((((signed char)(b - 1)) * 4) + (unsigned int)t->vals);
    d[1] = ((F32 *)t->vals)[(signed char)(b - 1) - v];
    b = t->b8;
    tb = t->tags[(signed char)b - v];
    e = (unsigned char *)(((signed char)b) + (unsigned int)t->tags);
    e[1] = tb;
    b = t->b8;
    t->b8 = b + 1;
    return 0;
}
}

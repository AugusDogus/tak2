// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void ts_PushInt(void*, int, int);
void AnimScript__SetLabelAddress(void*, int, int);
void ts_Advance(void*, int, int);
int ts_PopInt(void*, int);
typedef struct {
    char pad[8];
    S8 b8;
    S8 b9;
    char pad2[12 - 10];
    S32 w12;
    S32 w16;
} Sub;
typedef struct {
    char pad[252];
    GP(Sub) sub;
} State;
}
// As AnimScript__CallActorLabel with a single value b; returns the channel result and, when c is set and the result is valid, records it.
extern "C" int AnimScript__CallActorLabelWithResult(State *s, int label, int val, int flag) {
    Sub *sub = s->sub;
    int sav12;
    int sav16;
    int res;
    sav12 = sub->w12;
    sav16 = sub->w16;
    ts_PushInt(s, 3, val);
    AnimScript__SetLabelAddress(s, 3, label);
    ts_Advance(s, 3, 1);
    s->sub->w12 = sav12;
    s->sub->w16 = sav16;
    res = ts_PopInt(s, 3);
    if ((flag != 0) && (res != -1)) {
        sub = s->sub;
        sub->b9 = -1;
        sub->b8 = -1;
        AnimScript__SetLabelAddress(s, 3, res);
    }
    return res;
}

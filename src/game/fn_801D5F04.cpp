// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void fn_802AB564(void*, int, int);
void fn_802A5998(void*, int, int);
void fn_802A5A0C(void*, int, int);
int fn_802AB650(void*, int);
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
// As fn_801D5E08 with a single value b; returns the channel result and, when c is set and the result is valid, records it.
extern "C" int fn_801D5F04(State *s, int label, int val, int flag) {
    Sub *sub = s->sub;
    int sav12;
    int sav16;
    int res;
    sav12 = sub->w12;
    sav16 = sub->w16;
    fn_802AB564(s, 3, val);
    fn_802A5998(s, 3, label);
    fn_802A5A0C(s, 3, 1);
    s->sub->w12 = sav12;
    s->sub->w16 = sav16;
    res = fn_802AB650(s, 3);
    if ((flag != 0) && (res != -1)) {
        sub = s->sub;
        sub->b9 = -1;
        sub->b8 = -1;
        fn_802A5998(s, 3, res);
    }
    return res;
}

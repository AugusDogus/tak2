#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
struct K { char pad[0x14]; F32 f14, f18; };
struct O { char pad[8]; F32 f8; char pad2[0x20 - 0xc]; S32 n; GP(char) keys; };
extern "C" {
extern F32 lbl_80382D3C[];
extern F32 lbl_80382D40[];
extern F32 lbl_80382D44[];
extern char lbl_80382D00[];
void fn_801B77D8(char*, ...);
int fn_8026BB24(O*);
}
extern "C" float fn_8026DCDC(O* o, float t) {
    if (t < lbl_80382D3C[0] || t > lbl_80382D40[0]) {
        fn_801B77D8(lbl_80382D00, (double)t);
        t = lbl_80382D44[0];
    }
    char* keys = o->keys;
    float z = lbl_80382D44[0];
    float first = *(F32*)(keys + 0x18);
    if (first != z) {
        K* last = (K*)(keys + o->n * 0x1c - 0x1c);
        float end = last->f18 + last->f14;
        if (t >= first) {
            if (t > end) t = end;
        } else {
            t = first;
        }
    } else if (fn_8026BB24(o)) {
        float per = o->f8;
        if (!(t >= z)) {
            do t = t + per; while (t < z);
        }
        if (t > per) {
            do t = t - per; while (t > per);
        }
    } else {
        if (t < z) t = z;
        else {
            float per = o->f8;
            if (t > per) t = per;
        }
    }
    return t;
}

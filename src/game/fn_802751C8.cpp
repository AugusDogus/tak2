#include "port/types.h"
struct S { S32 f0, f4; };
extern "C" {
extern char lbl_803831D4[];
void* fn_8027342C(int);
void* fn_8027345C(void);
int fn_80274F60(int, char*, void*, int);
int fn_80275B34(int, int);
}
extern "C" void* fn_802751C8(S* s) {
    void* p = fn_8027342C(12);
    while (p) {
        int v, t;
        if (s->f4) {
            int r = fn_80274F60(0x62, lbl_803831D4, p, 0);
            if (!r) goto next;
            v = fn_80275B34(r, 0);
            t = s->f4;
        } else {
            if (s->f0 == fn_80274F60(0x21, lbl_803831D4, p, 0)) return p;
            if (s->f0 == fn_80274F60(0x20, lbl_803831D4, p, 0)) return p;
            v = fn_80274F60(0x27, lbl_803831D4, p, 0);
            t = s->f0;
        }
        if (t == v) return p;
    next:
        p = fn_8027345C();
    }
    return 0;
}

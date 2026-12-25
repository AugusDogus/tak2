#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" int fn_80190C20(char* a, const char* b);   // a string (was int: a truncated pointer on the host; 2026-10-07)
struct It { S32 x; S32 name; };
struct Ring {
    GP(GP(It)) a; S32 n;
    GP(It)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(It)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct O { char pad[0x1c]; GP(Ring) r; };
extern "C" int fn_802F702C(O* o, char* s) {
    if (!s || *s == 0) return -1;
    int n = o->r->n;
    for (int i = 0; i < n; i++) {
        if (!fn_80190C20(s, (const char*)o->r->At(i)->name)) return i;
    }
    return -1;
}

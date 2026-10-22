#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" int fn_80190C20(char* a, const char* b);   // a string (was int: a truncated pointer on the host; 2026-10-07)
struct Ring { GP(GP(void)) a; S32 n; };
struct O { char pad[0x1c]; GP(Ring) r; };
struct It { S32 x; S32 name; };
extern "C" int fn_802F702C(O* o, char* s) {
    if (s) {
        if (*s != 0) {
            int i = 0;
            int n = o->r->n;
            if (i < n) {
                do {
                    int k = i;
                    Ring* r = o->r; int m = r->n;
                    while (k < 0) k += m;
                    GP(void)* a = r->a;
                    while (k >= m) k -= m;
                    if (!fn_80190C20(s, (const char*)((It*)a[k])->name)) return i;
                    i++;
                } while (i < n);
            }
        }
    }
    return -1;
}

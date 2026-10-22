#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
struct V { S32 d; virtual int Get(int); };
struct O { char pad[0x14]; GP(V) v; S32 n; S32 first; char pad2[4]; GP(S32) arr; };
extern "C" int fn_80256BD0(O* o, int idx, S32* out1, S32* out2) {
    if (o->v && idx >= 0 && o->n > 0) {
        int n = o->n;
        int first = o->first;
        int base = first;
        int i = 0;
        if (idx >= base) {
            int step = base;
            do {
                i++;
                step--;
                if (i >= n) return 0;
                base += step;
            } while (idx >= base);
        }
        if (i >= n) return 0;
        int k = idx + first - base;
        *out1 = o->v->Get(o->arr[i]);
        *out2 = o->v->Get(o->arr[k]);
        return 1;
    }
    return 0;
}

#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
struct V { S32 d; virtual int Get(int); };
struct O { char pad[0x14]; GP(V) v; S32 n; S32 first; char pad2[4]; GP(S32) arr; };
// Splits a triangular index into its row and column and translates both.
extern "C" int fn_80256BD0(O* o, int idx, S32* out1, S32* out2) {
    if (o->v && idx >= 0) {
        int i = 0;
        if (o->n > 0) {
            int base = o->first;
            while (idx >= base) {
                i++;
                if (i >= o->n) return 0;
                base += o->first - i;
            }
            if (i >= o->n) return 0;
            base = idx + o->first - base;
            *out1 = o->v->Get(o->arr[i]);
            *out2 = o->v->Get(o->arr[base]);
            return 1;
        }
    }
    return 0;
}

#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0
struct O { char pad[4]; S32 mode; S32 n; U32 mask; GP(S32) tbl; };
extern "C" int fn_8020CAE0(int);
extern "C" int fn_8025EAC0(int unused, O* o)
{
    int r = 0;
    switch (o->mode) {
    case 1:
        r = o->tbl[fn_8020CAE0(o->n)];
        break;
    case 2: {
        int free[0x20];
        int cnt = 0;
        int i = 0;
        if (i < o->n) {
            unsigned m = o->mask;
            S32* p = free;
            do {
                if ((m & (1 << i)) == 0) {
                    *p = i;
                    cnt++;
                    p++;
                }
                i++;
            } while (i < o->n);
        }
        int pick;
        if (cnt == 0) {
            o->mask = cnt;
            pick = fn_8020CAE0(o->n);
        } else
            pick = free[fn_8020CAE0(cnt)];
        o->mask = o->mask | (1 << pick);
        r = o->tbl[pick];
        break;
    }
    case 3: {
        int pick;
        if (fn_8020CAE0(100) <= 19)
            pick = fn_8020CAE0(o->n);
        else
            pick = (unsigned)(o->mask + 1) % (unsigned)o->n;
        o->mask = pick;
        r = o->tbl[pick];
        break;
    }
    }
    return r;
}

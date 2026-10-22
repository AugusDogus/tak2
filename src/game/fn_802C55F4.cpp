#include "port/types.h"
#include "game/vtab.h"
struct O { GP(S32) p; S32 n; };
extern "C" void fn_802C55F4(O* o, int v)
{
    int n = o->n;
    int i = 0;
    if (i >= n) return;
    int off = 0;
    do {
        S32* p = o->p;
        if (*(S32*)((char*)p + off) == 0) {
            *(S32*)((char*)p + off) = v;
            return;
        }
        i++;
        off += 4;
    } while (i < o->n);
}

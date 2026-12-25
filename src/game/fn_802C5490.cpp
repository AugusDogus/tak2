#include "port/types.h"
#include "game/vtab.h"
struct O { GP(S32) p; S32 n; };
extern "C" void SpatialGrid__InitCellList(O* o, S32* p, int n)
{
    int i = 0;
    o->p = p;
    o->n = n;
    if (i >= n) return;
    int z = 0;
    int off = 0;
    do {
        char* e = (char*)o->p;
        i++;
        char* t = (char*)off;
        t += (long)e;   // (long): 32-bit on the console, pointer-sized on the host (was (int): truncated the host pointer)
        *(S32*)t = z;
        off += 4;
    } while (i < o->n);
}

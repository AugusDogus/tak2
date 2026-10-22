#include "port/types.h"
struct O { char pad[0x168]; S32 h; S32 slot[1]; };
extern "C" {
extern char lbl_803831D4[];
int fn_80274F60(int, void*, int, int);
}
extern "C" int fn_80281E8C(int a, O* o, int c)
{
    int h = fn_80274F60(0x100, lbl_803831D4, a, 0);
    if (!a || !h) return 0;
    if (o) {
        o->slot[c] = h;
        o->h = h;
    }
    return a;
}

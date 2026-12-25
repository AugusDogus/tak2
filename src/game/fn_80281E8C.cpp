#include "port/types.h"
struct O { char pad[0x168]; S32 h; S32 slot[1]; };
extern "C" {
extern char lbl_803831D4[];
int dblFindSection(int, void*, int, int);
}
extern "C" int AnimationTable__BindAnimation(int a, O* o, int c)
{
    int h = dblFindSection(0x100, lbl_803831D4, a, 0);
    if (!a || !h) return 0;
    if (o) {
        o->slot[c] = h;
        o->h = h;
    }
    return a;
}

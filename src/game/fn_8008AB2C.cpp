#include "port/types.h"
struct O { char a[0x10]; U32 flags; char b[0x740 - 0x14]; S32 has; char c[0xc]; S32 v; };
// Set the optional value v (-1 = none) and clear flag 0x400.
extern "C" void fn_8008AB2C(O* p, int v)
{
    if (v == -1) {
        p->has = 0;
    } else {
        p->has = 1;
        p->v = v;
    }
    p->flags &= ~0x400;
}

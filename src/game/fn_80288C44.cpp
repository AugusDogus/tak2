#include "port/types.h"
struct V3 { S32 x, y, z; };
struct N {
    char pad0;
    unsigned char b1;
    U16 h2;
    GP(void) p4;
    char pad[0xc - 8];
    V3 v;
    char pad2[0x24 - 0x18];
    F32 f24, f28, f2c, f30, f34, f38, f3c;
    unsigned char b40;
};
extern "C" const float lbl_80383A3C[];
extern "C" N* WindMgr__AllocEntry(int);
extern "C" void* fn_80288C44(V3* p, float a, float b, float c, float d, float e, float g, float h, int fl, unsigned char flags, int arg) {
    N* n = WindMgr__AllocEntry(arg);
    if (!n) return 0;
    n->b1 = 2;
    n->h2 = fl | (n->h2 | 0x31);
    n->v = *p;
    n->f24 = a;
    n->f28 = b;
    n->f2c = c;
    n->f30 = d;
    n->f34 = e;
    n->f3c = h;
    n->f38 = g;
    n->b40 = flags;
    if (g != lbl_80383A3C[0] && !(flags & 4)) n->b40 = flags | 2;
    return n->p4;
}

#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Nd {
    char pad0; unsigned char f1; U16 f2; S32 f4; char pad1[4]; V3 a; V3 b; V3 c; V3 d; V3 e; char pad2[0x60 - 0x48];
    F32 f60, f64, f68, f6c, f70, f74, f78; unsigned char f7c;
};
extern "C" {
extern const F32 lbl_80383A40[];
Nd* WindMgr__AllocEntry(int);
}
extern "C" int fn_80288D58(V3* a, V3* b, V3* c, V3* d, float s, float f2, float f3, float f4, int flags, int byte, int kind)
{
    Nd* n = WindMgr__AllocEntry(kind);
    if (!n)
        return 0;
    n->f1 = 3;
    n->f2 = flags | (n->f2 | 0x31);
    n->a = *a;
    n->b = *b;
    n->c = *c;
    n->d = *d;
    n->e = *d;
    n->f60 = s;
    n->f64 = s * s;
    n->f68 = f2;
    n->f70 = f3;
    n->f6c = lbl_80383A40[0];
    n->f74 = f3;
    n->f78 = f4;
    n->f7c = byte;
    if (b->x != lbl_80383A40[0] || b->y != lbl_80383A40[0] || b->z != lbl_80383A40[0])
        n->f7c |= 1;
    if (c->x != lbl_80383A40[0] || c->y != lbl_80383A40[0] || c->z != lbl_80383A40[0])
        n->f7c |= 2;
    return n->f4;
}

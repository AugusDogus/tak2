#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
struct V3 { F32 x, y, z; };
struct Box { V3 c; F32 ext; };
extern "C" {
extern const F32 lbl_8037F758[];
int fn_8021DB80(float, Box*, V3*, V3*, V3*);   // out a4=3
int fn_8021DF08(float, Box*, V3*, V3*, V3*);   // out a4=3
}
static inline int Inside(Box* b, V3* p)
{
    V3 a;
    V3 d;
    d.x = p->x - b->c.x;
    d.y = p->y - b->c.y;
    d.z = p->z - b->c.z;
    a.x = __builtin_fabsf(d.x);
    a.y = __builtin_fabsf(d.y);
    a.z = __builtin_fabsf(d.z);
    int r = 0;
    if (!(a.x > b->ext) && !(a.y > b->ext))
        r = a.z <= b->ext;
    return r;
}
extern "C" int fn_8021D9C8(Box* b, V3* p, V3* q)
{
    int ia = Inside(b, p);
    int ib = Inside(b, q);
    PORT_TEMP0(V3, out);   // filled by the guest callee
    if (ia && ib) return 1;
    if (!ia) {
        if (!fn_8021DB80(lbl_8037F758[0], b, p, q, &out))
            return 0;
        *p = out;
    }
    if (!ib) {
        if (!fn_8021DF08(lbl_8037F758[0], b, p, q, &out))
            return 0;
        *q = out;
    }
    return 1;
}

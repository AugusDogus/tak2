#include "math/vec.h"
struct H { char pad[0xc]; U32 n; };
struct O {
    char pad[0x160];
    GP(H) h;
    GP(S32) ids;
    GP(Vec3f) v;
};
extern "C" int CActor_GetBoneMatrix(O*, int, unsigned char*);
extern "C" int fn_8023B9D0(O*, int);
// Adds *d to the offset of the part that the slot a belongs to.
extern "C" int fn_80251DF4(O* o, int a, Vec3f* d)
{
    if (!o->h) return 0;
    unsigned char b;
    if (!CActor_GetBoneMatrix(o, a, &b)) return 0;
    int id = fn_8023B9D0(o, b);
    unsigned i;
    for (i = 0; i < o->h->n; i++)
        if (id == o->ids[i]) break;
    if (i == o->h->n) return 0;
    o->v[i] += *d;
    return 1;
}

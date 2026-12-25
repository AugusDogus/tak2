// ppcdiff-run: PPC_SEEDSTUB=1
#include "math/vec.h"
struct Mat3 : Mtx33 {
    // Diagonal scale matrix.
    Mat3(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
struct Range { Vec3f lo, hi; };
struct Shape {
    S32 kind;
    Range range;
};
struct Part {
    S32 id;
    Shape shape;
    char pad20[0x3c];
};
struct Table { char pad0[8]; GP(Part) parts; U32 n; };
struct O {
    char pad0[0x160];
    GP(Table) t;
    GP(S32) ids;
};
extern "C" int fn_8023B958(O*, int, unsigned char*);
extern "C" int fn_8023B9D0(O*, int);
// Scales the bounds of the part that the slot a belongs to.
extern "C" int fn_80251C44(O* o, int a, Vec3f* s)
{
    if (!o->t) return 0;
    unsigned char b;
    if (!fn_8023B958(o, a, &b)) return 0;
    int id = fn_8023B9D0(o, b);
    unsigned i;
    for (i = 0; i < o->t->n; i++)
        if (id == o->ids[i]) break;
    if (i == o->t->n) return 0;
    Shape* shape = &o->t->parts[i].shape;
    Range& r = shape->range;
    r.lo = r.lo * Mat3(*s);
    r.hi = r.hi * Mat3(*s);
    return 1;
}

// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00200000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000000,a1+0x78=0x92000000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000004,a1+0x78=0x92000000,0x92000008=0x3f800000,0x92000000=0x92100000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000004,a1+0x78=0x92000000,0x92000008=0,0x9200000c=0x3f800000,0x92000004=0x92100000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000004,a1+0x78=0x92000000,0x92000008=0,0x9200000c=0,0x92000008=0x92100000
// ppcdiff-run: --sane PPC_POKE=a1+0=0x00000000,a1+0x78=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x00000000,a1+0x78=0x92000000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Strip;
struct Driver { VS5(a) virtual void Place(Strip* o); };
struct Node { char pad[0x14]; char path[4]; };
struct Split { GP(Node) n[2]; union { GP(Node) node; F32 side; } last; F32 side1; };   // the third node shares its word with the first sign
struct Segment { Vec3f a, b; };
struct Strip {
    U8 b0, flags;
    U16 kind;
    char pad4[0x10 - 4];
    char offset[0x50 - 0x10];
    Vec3f closest;              // +0x50
    F32 dist;                   // +0x5c
    Segment seg;                // +0x60
    union { GP(Driver) driver; GP(Node) node; GP(Split) split; } u;     // +0x78
    Node* Current() const {
        float zero = 0.0f;
        if (!(kind & 4)) return u.node;
        Split* s = u.split;
        if (!(zero >= s->last.side)) return s->n[0];
        if (!(zero >= s->side1)) return s->n[1];
        return s->last.node;
    }
};
extern "C" {
Vec3f fn_8026FCB8(Segment*);                // closest point of a path segment
void fn_8026FF48(void*, Segment*, void*);   // place a path segment at a point
}
// Positions a water strip emitter: a scripted one is placed by its driver. Otherwise the path node comes from +0x78
// directly, or from a three-way split chosen by the signs of the split's +8 and +0xc.
extern "C" void fn_80307C8C(Strip* o)
{
    if (o->flags & 0x20) {
        o->u.driver->Place(o);
    } else {
        Node* n = o->Current();
        if (n) {
            fn_8026FF48(n->path, &o->seg, o->offset);
            o->closest = fn_8026FCB8(&o->seg);
            o->dist = (o->closest - o->seg.a).Length();
        }
    }
}

#include "port/types.h"
extern "C" char lbl_8038B3C8[];          // vtable
struct Ring {
    GP(S32) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 a;
    S32 b;
    Ring(int c, int g, int z) { data = new int[c]; cap = c; grow = g; count = z; a = z; b = z; }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    RingRef(int c, int g, int z, int one) { r = new Ring(c, g, z); owns = one; r->b = one; }
};
struct Obj { GP(char) vt; RingRef list; };
inline void* operator new(unsigned, void* p) { return p; }
// Ctor: vtable, owned ring of 8 (grow 8).
extern "C" Obj* fn_802E7664(Obj* o)
{
    o->vt = lbl_8038B3C8;
    new (&o->list) RingRef(8, 8, 0, 1);
    return o;
}

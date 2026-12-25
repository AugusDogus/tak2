#include "port/types.h"
struct Ring {
    GP(S32) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 owns;
    Ring(int c, int g, int z, int o) { data = new int[c]; cap = c; clear = z; owns = o; grow = g; count = z; }
};
inline void* operator new(unsigned, void* p) { return p; }
struct Obj {
    S32 w0, w4, w8, wc, w10, w14;
    Ring list;                           // +0x18
    S32 w30, w34, w38;
};
// Ctor: embedded ring of 0x30 (grow 0x30, owned), all other fields zero.
extern "C" Obj* LightMgr__Construct(Obj* o)
{
    new (&o->list) Ring(0x30, 0x30, 0, 1);
    o->w4 = 0;
    o->wc = 0;
    o->w10 = 0;
    o->w8 = 0;
    o->w0 = 0;
    o->w30 = 0;
    o->w14 = 0;
    o->w34 = 0;
    o->w38 = 0;
    return o;
}

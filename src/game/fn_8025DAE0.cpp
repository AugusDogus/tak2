#include "port/types.h"
extern "C" {
extern char lbl_80382210[];              // vtable
char* fn_8025FF6C(char*);                // base ctor
}
struct Elem { char b[0x50]; };
struct Ring {
    GP(Elem) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 owns;
    Ring(int c, int g, int z) { data = new Elem[c]; cap = c; clear = z; count = z; grow = g; owns = 1; }
};
struct Obj {
    char base[0xb0];
    GP(char) vt;                            // +0xb0
    Ring items;                          // +0xb4
};
inline void* operator new(unsigned, void* p) { return p; }
// Ctor: base, vtable, ring of 8 0x50-byte elements (grow 4, owned).
extern "C" Obj* fn_8025DAE0(Obj* o)
{
    fn_8025FF6C((char*)o);
    o->vt = lbl_80382210;
    new (&o->items) Ring(8, 4, 0);
    return o;
}

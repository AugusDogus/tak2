#include "port/types.h"
struct Pads { GP(char) vt; S32 state; S32 a[4]; };
extern "C" {
extern char lbl_80379160[];              // base vtable
extern char lbl_80379068[];              // pads vtable
void fn_801AEB60(Pads*);                 // base ctor body (empty)
}
// Pads ctor: base, state 0, four zeroed words (+0x8..+0x14).
extern "C" Pads* fn_801AE734(Pads* o)
{
    o->vt = lbl_80379160;
    fn_801AEB60(o);
    o->vt = lbl_80379068;
    o->state = 0;
    for (int i = 3; i >= 0; i--) o->a[i] = 0;
    return o;
}

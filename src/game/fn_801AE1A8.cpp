#include "port/types.h"
struct Obj { S32 value; GP(char) vt; };
extern "C" char lbl_80379048[];          // vtable
// Ctor: value, vtable.
extern "C" Obj* fn_801AE1A8(Obj* o, int v)
{
    o->value = v;
    o->vt = lbl_80379048;
    return o;
}

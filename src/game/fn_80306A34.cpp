#include "port/types.h"
extern "C" char lbl_8038B348[];          // vtable
struct Obj { GP(char) vt; S32 w[7]; };
// Ctor: vtable, seven zero words.
extern "C" Obj* fn_80306A34(Obj* o)
{
    o->vt = lbl_8038B348;
    o->w[0] = 0; o->w[1] = 0; o->w[2] = 0; o->w[3] = 0; o->w[4] = 0; o->w[5] = 0; o->w[6] = 0;
    return o;
}

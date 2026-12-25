#include "port/types.h"
extern "C" {
extern char lbl_80379288[];              // vtable
void fn_801AB6F8(char*, int, const char*, int);   // init
}
struct Obj { S32 a, b, c, d; char body[0xa8 - 0x10]; GP(char) vt; };
// Ctor: vtable (+0xa8), zero header, then init with no name.
extern "C" Obj* GameApp__Construct(Obj* o)
{
    o->vt = lbl_80379288;
    o->a = 0;
    o->b = 0;
    o->d = 0;
    fn_801AB6F8((char*)o, 0, 0, 0);
    return o;
}

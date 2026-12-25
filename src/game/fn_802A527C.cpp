#include "port/types.h"
struct Obj { S32 a, b, c, d; };
// Ctor: 0x100, 0x100, 1, 0.
extern "C" Obj* IdGenerator__Construct(Obj* o)
{
    o->a = 0x100;
    o->b = 0x100;
    o->c = 1;
    o->d = 0;
    return o;
}

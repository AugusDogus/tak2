#include "port/types.h"
struct Obj { S32 a, b, c; };
// Ctor: three zero words.
extern "C" Obj* fn_801CA4CC(Obj* o)
{
    o->a = 0;
    o->c = 0;
    o->b = 0;
    return o;
}

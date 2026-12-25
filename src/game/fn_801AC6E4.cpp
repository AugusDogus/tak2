#include "port/types.h"
struct Base { S32 a, b, magic; GP(char) vt; };
extern "C" char lbl_80378F48[];          // vtable
// Base ctor: vtable, 0xBADBAD marker, two zero words.
extern "C" Base* StorageDevice__Construct(Base* o)
{
    o->vt = lbl_80378F48;
    o->magic = 0xbadbad;
    o->a = 0;
    o->b = 0;
    return o;
}

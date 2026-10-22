#include "port/types.h"
struct O { char pad[0xaad4]; F32 a; F32 b; F32 pad2[1]; F32 c; };
extern "C" void fn_802CED3C(O* o, float a, float b, float c)
{
    o->a = a;
    o->b = b;
    o->c = c;
}

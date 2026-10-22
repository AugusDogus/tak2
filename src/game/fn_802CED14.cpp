#include "port/types.h"
struct O { char pad[0xaaac]; F32 a; F32 b; };
extern "C" void fn_802CED14(O* o, float a, float b)
{
    o->a = a;
    o->b = b;
}

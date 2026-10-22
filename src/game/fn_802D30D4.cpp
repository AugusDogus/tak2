#include "port/types.h"
struct O { char pad[0x1c]; S32 i1c; S32 i20; char pad2[8]; F32 f2c; F32 f30; };
extern "C" void fn_802D30D4(O* o)
{
    o->f2c = (float)o->i1c;
    o->f30 = (float)o->i20;
}

#include "port/types.h"
struct O { char pad[0x88]; F32 f88, f8c; char pad1[0x18]; F32 fa8, fac; char pad2[0x18]; F32 fc8, fcc; char pad3[0x18]; F32 fe8, fec; };
extern "C" void Sphere__SetUVRect(O* o, float a, float b, float c, float d)
{
    o->f88 = a;
    o->f8c = b;
    o->fa8 = c;
    o->fcc = d;
    o->fe8 = a;
    o->fac = b;
    o->fc8 = c;
    o->fec = d;
}

#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
float fn_8026BB1C(char* h);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS1(a) virtual Vec3f Get(float t); };   // slot 1
// Pushes the vector the owner's handle (+0x410) returns for (channel float * its scale).
extern "C" void fn_801DC648(char* o, int ch)
{
    float f = fn_802AB6B8(o, ch);
    Hd* h = PORT_F(Hd*, PORT_F(char*, o, 0xc8), 0x410);
    Vec3f v = h->Get(f * fn_8026BB1C((char*)h));
    Vec3f* pv = &v;
    fn_802AB5A4(o, ch, v.x);
    fn_802AB5A4(o, ch, pv->y);
    fn_802AB5A4(o, ch, pv->z);
}

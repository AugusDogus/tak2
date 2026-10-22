#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_802AB650(void* o, int ch);
void fn_8026DCDC(char* h, float f);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS1(a) virtual Vec3f Get(); };   // slot 1
// Applies the channel float to the handle in the channel, then pushes the vector it returns.
extern "C" void fn_801DC6F0(char* o, int ch)
{
    float f = fn_802AB6B8(o, ch);
    Hd* h = (Hd*)fn_802AB650(o, ch);
    fn_8026DCDC((char*)h, f);
    Vec3f v = h->Get();
    Vec3f* pv = &v;
    fn_802AB5A4(o, ch, v.x);
    fn_802AB5A4(o, ch, pv->y);
    fn_802AB5A4(o, ch, pv->z);
}

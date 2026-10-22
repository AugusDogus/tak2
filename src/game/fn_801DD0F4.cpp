#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes (z, y, x) of the channel vector rotated by the entry's matrix (+0x40) and moved by its position (+0x34).
extern "C" void fn_801DD0F4(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    char* e = fn_801D5FBC(o, ch, 0);
    v.x = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    pv->z = fn_802AB6B8(o, ch);
    Vec3f w = v * PORT_F(Mtx33, e, 0x40) + PORT_F(Vec3f, e, 0x34);
    fn_802AB5A4(o, ch, w.z);
    fn_802AB5A4(o, ch, w.y);
    fn_802AB5A4(o, ch, w.x);
}

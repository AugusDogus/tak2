#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037C8B4[];
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the position vector of the channel's entry (a constant vector when there is none) as three floats.
extern "C" void fn_801D61C8(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    float k = lbl_8037C8B4[0];
    v.x = k;
    pv->y = k;
    pv->z = k;
    char* p = fn_801D5FBC(o, ch, 0);
    if (p) v = PORT_F(Vec3f, p, 0x34);
    fn_802AB5A4(o, ch, v.x);
    fn_802AB5A4(o, ch, pv->y);
    fn_802AB5A4(o, ch, pv->z);
}

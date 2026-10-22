#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the three floats of the entry's vector (+0x2c4).
extern "C" void fn_801DA934(char* o, int ch)
{
    Vec3f v = PORT_F(Vec3f, fn_801D5FBC(o, ch, 0), 0x2c4);
    Vec3f* pv = &v;
    fn_802AB5A4(o, ch, v.x);
    fn_802AB5A4(o, ch, pv->y);
    fn_802AB5A4(o, ch, pv->z);
}

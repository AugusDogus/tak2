#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C9D4[];
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Fwd3 { char pad[0x18]; F32 x, y, z; Vec3f Get() const { return Vec3f(x, y, z); } };
// Pushes the owner's forward vector (row 2 of the matrix at +0x40) normalised and scaled by the channel float.
extern "C" void fn_801DCDBC(char* o, int ch)
{
    Vec3f v;
    Fwd3* m = (Fwd3*)(PORT_F(char*, o, 0xc8) + 0x40);
    float s = fn_802AB6B8(o, ch);
    Vec3f t;
    t = m->Get();
    v = t;
    float l = v.Length();
    v *= lbl_8037C9D4[0] / l;
    v *= s;
    Vec3f* pv = &v;
    fn_802AB5A4(o, ch, v.x);
    fn_802AB5A4(o, ch, pv->y);
    fn_802AB5A4(o, ch, pv->z);
}

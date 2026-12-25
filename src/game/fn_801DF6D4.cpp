#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
struct M33 { F32 m[9]; Vec3f Row2() const { return Vec3f(m[6], m[7], m[8]); } };
struct Ent { char pad[0x40]; M33 rot; };
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
// Pushes the entry's forward vector (row 2 of its matrix) normalised and scaled by the channel float.
extern "C" void fn_801DF6D4(void* o, int ch)
{
    Vec3f v;
    Vec3f& r = v;
    Ent* e = (Ent*)fn_801D5FBC(o, ch, 0);
    float s = fn_802AB6B8(o, ch);
    v = e->rot.Row2();
    Norm(v);
    v *= s;
    fn_802AB5A4(o, ch, v.x);
    fn_802AB5A4(o, ch, r.y);
    fn_802AB5A4(o, ch, r.z);
}

#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
struct M33 { F32 m[9]; Vec3f Row2() const { return Vec3f(m[6], m[7], m[8]); } };
struct Ent { char pad[0x40]; M33 rot; };
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
// Pushes the entry's forward vector (row 2 of its matrix) normalised and scaled by the channel float.
extern "C" void GetOtherActorForwardVector(void* o, int ch)
{
    Vec3f v;
    Vec3f& r = v;
    Ent* e = (Ent*)ts_PopActor(o, ch, 0);
    float s = ts_PopFloat(o, ch);
    v = e->rot.Row2();
    Norm(v);
    v *= s;
    ts_PushFloat(o, ch, v.x);
    ts_PushFloat(o, ch, r.y);
    ts_PushFloat(o, ch, r.z);
}

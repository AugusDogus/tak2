#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
int fn_802AB650(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
char* fn_801D5FBC(void* a, int b, int c);
extern F32 lbl_80406F8C;
void fn_801B74A0(float yawDeg, float dist, Vec3f* from, Vec3f* to);
}
// Rotates a channel vector by an angle and distance and pushes the resulting x and z.
extern "C" void fn_801E109C(char* o, int ch)
{
    PORT_TEMP0(Vec3f, v);
    Vec3f* pv = &v;
    v.x = fn_802AB6B8(o, ch);
    pv->z = fn_802AB6B8(o, ch);
    float dist = fn_802AB6B8(o, ch);
    float yaw = fn_802AB6B8(o, ch);
    Vec3f out;
    fn_801B74A0(yaw * lbl_80406F8C, dist, pv, &out);
    fn_802AB5A4(o, ch, out.x);
    fn_802AB5A4(o, ch, out.z);
}

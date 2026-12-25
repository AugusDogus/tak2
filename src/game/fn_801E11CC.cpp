#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
int fn_802AB650(void* o, int ch);
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
void fn_801BDA74(Vec3f*, Vec3f*, int);
}
inline void SetRotY(Mtx33& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
// Channel point, heading and length: passes the point and the point len ahead of it to fn_801BDA74 with the channel int.
extern "C" void fn_801E11CC(void* o, int ch)
{
    Mtx33 R;
    float x = fn_802AB6B8(o, ch);
    float y = fn_802AB6B8(o, ch);
    float z = fn_802AB6B8(o, ch);
    float ang = fn_802AB6B8(o, ch);
    float len = fn_802AB6B8(o, ch);
    int n = fn_802AB650(o, ch);
    SetRotY(R, ang);
    Vec3f d(0.0f, 0.0f, len);
    Vec3f pos(x, y, z);
    Vec3f q = pos + d * R;
    fn_801BDA74(&pos, &q, n);
}

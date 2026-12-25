#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
int ts_PopInt(void* o, int ch);
float sinf(float);   // sinf
float cosf(float);   // cosf
void fn_801BDA74(Vec3f*, Vec3f*, int);
}
inline void SetRotY(Mtx33& r, float a)
{
    float s = sinf(a);
    float c = cosf(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
// Channel point, heading and length: passes the point and the point len ahead of it to fn_801BDA74 with the channel int.
extern "C" void ScriptDrawHeading(void* o, int ch)
{
    Mtx33 R;
    float x = ts_PopFloat(o, ch);
    float y = ts_PopFloat(o, ch);
    float z = ts_PopFloat(o, ch);
    float ang = ts_PopFloat(o, ch);
    float len = ts_PopFloat(o, ch);
    int n = ts_PopInt(o, ch);
    SetRotY(R, ang);
    Vec3f d(0.0f, 0.0f, len);
    Vec3f pos(x, y, z);
    Vec3f q = pos + d * R;
    fn_801BDA74(&pos, &q, n);
}

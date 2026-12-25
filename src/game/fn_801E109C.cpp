#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
int ts_PopInt(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
char* ts_PopActor(void* a, int b, int c);
extern F32 lbl_80406F8C;
void MathUtil__OffsetPointXZByAngle(float yawDeg, float dist, Vec3f* from, Vec3f* to);
}
// Rotates a channel vector by an angle and distance and pushes the resulting x and z.
extern "C" void MathUtil__SetPointPosXZ(char* o, int ch)
{
    PORT_TEMP0(Vec3f, v);
    Vec3f* pv = &v;
    v.x = ts_PopFloat(o, ch);
    pv->z = ts_PopFloat(o, ch);
    float dist = ts_PopFloat(o, ch);
    float yaw = ts_PopFloat(o, ch);
    Vec3f out;
    MathUtil__OffsetPointXZByAngle(yaw * lbl_80406F8C, dist, pv, &out);
    ts_PushFloat(o, ch, out.x);
    ts_PushFloat(o, ch, out.z);
}

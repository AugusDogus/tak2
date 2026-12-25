#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the squared length of a channel vector.
extern "C" void Math__Vector3LengthSquared(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    v.x = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    pv->z = ts_PopFloat(o, ch);
    ts_PushFloat(o, ch, (v * v).Ref().Sum());
}

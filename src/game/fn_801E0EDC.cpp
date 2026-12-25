#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the squared length of a 2D channel vector.
extern "C" void Math__Vector2LengthSquared(char* o, int ch)
{
    float v[2];
    F32* pv = v;
    v[0] = ts_PopFloat(o, ch);
    pv[1] = ts_PopFloat(o, ch);
    ts_PushFloat(o, ch, v[0] * v[0] + pv[1] * pv[1]);
}

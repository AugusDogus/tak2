#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the length of a 2D channel vector.
struct V2 { F32 x, y; float Len() const { return sqrtf(x * x + y * y); } };
extern "C" void Math__Vector2Length(char* o, int ch)
{
    V2 v;
    V2* pv = &v;
    v.x = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    ts_PushFloat(o, ch, v.Len());
}

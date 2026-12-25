#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
struct Ends { Vec3f b, a; };
// Pushes the squared distance between two channel vectors (z first).
extern "C" void GetDistanceSquared(char* o, int ch)
{
    Ends p;
    Vec3f* pb = &p.b;
    p.a.z = ts_PopFloat(o, ch);
    p.a.y = ts_PopFloat(o, ch);
    p.a.x = ts_PopFloat(o, ch);
    pb->z = ts_PopFloat(o, ch);
    pb->y = ts_PopFloat(o, ch);
    p.b.x = ts_PopFloat(o, ch);
    ts_PushFloat(o, ch, LenSq((p.a.Ref() - *pb).Ref()));
}

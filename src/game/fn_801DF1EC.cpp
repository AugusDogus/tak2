#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
struct Ends { Vec3f b, a; };
// Pushes the squared distance between two channel vectors (z first).
extern "C" void fn_801DF1EC(char* o, int ch)
{
    Ends p;
    Vec3f* pb = &p.b;
    p.a.z = fn_802AB6B8(o, ch);
    p.a.y = fn_802AB6B8(o, ch);
    p.a.x = fn_802AB6B8(o, ch);
    pb->z = fn_802AB6B8(o, ch);
    pb->y = fn_802AB6B8(o, ch);
    p.b.x = fn_802AB6B8(o, ch);
    fn_802AB5A4(o, ch, LenSq((p.a.Ref() - *pb).Ref()));
}

#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the squared distance between two points read from the channel (each z first).
extern "C" void fn_801DF1EC(char* o, int ch)
{
    Vec3f B;
    Vec3f* pb = &B;
    Vec3f A;
    A.z = fn_802AB6B8(o, ch);
    A.y = fn_802AB6B8(o, ch);
    A.x = fn_802AB6B8(o, ch);
    pb->z = fn_802AB6B8(o, ch);
    pb->y = fn_802AB6B8(o, ch);
    B.x = fn_802AB6B8(o, ch);
    Vec3f d = A - B;
    fn_802AB5A4(o, ch, (d * d).Ref().Sum());
}

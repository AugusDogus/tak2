#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Pos3 { char pad[0x30]; F32 x, y, z; Vec3f Pos() const { return Vec3f(x, y, z); } };
// Pushes the entry's position and its squared distance from the object's own point (+0x40).
extern "C" void fn_801D60AC(char* o, int ch)
{
    char* p = fn_801D5FBC(o, ch, 0);
    Vec3f a;
    a = ((Pos3*)(o + 0x10))->Pos();
    Vec3f* q = (Vec3f*)(p + 0x34);
    Vec3f d = a - *q;
    float sq = (d * d).Ref().Sum();
    fn_802AB5A4(o, ch, q->x);
    fn_802AB5A4(o, ch, q->y);
    fn_802AB5A4(o, ch, q->z);
    fn_802AB5A4(o, ch, sq);
}

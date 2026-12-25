#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushFloat(void* o, int ch, float v);
}
struct Pos3 { char pad[0x30]; F32 x, y, z; Vec3f Pos() const { return Vec3f(x, y, z); } };
// Pushes the entry's position and its squared distance from the object's own point (+0x40).
extern "C" void Actor__GetPosition(char* o, int ch)
{
    char* p = ts_PopActor(o, ch, 0);
    Vec3f a;
    a = ((Pos3*)(o + 0x10))->Pos();
    Vec3f* q = (Vec3f*)(p + 0x34);
    Vec3f d = a - *q;
    float sq = (d * d).Ref().Sum();
    ts_PushFloat(o, ch, q->x);
    ts_PushFloat(o, ch, q->y);
    ts_PushFloat(o, ch, q->z);
    ts_PushFloat(o, ch, sq);
}

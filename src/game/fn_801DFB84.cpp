#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushFloat(void* o, int ch, float v);
}
static inline float LengthSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
// Pushes the squared horizontal (x/z) distance between the entry's position (+0x34) and the owner's block position.
extern "C" void GetOtherActorXZDistanceSquared(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    Vec3f d = *(Vec3f*)(e + 0x34) - *(Vec3f*)(PORT_F(char*, o, 0xc8) + 0x34);
    ts_PushFloat(o, ch, LengthSqXZ(d));
}

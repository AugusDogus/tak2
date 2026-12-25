#include "port/types.h"
#include "math/vec.h"
extern "C" {
float sqrtf(float x);
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the horizontal (x/z) distance between the owner and the entry.
static inline void Inline1(Vec3f& d, int ch, char* o) { ts_PushFloat(o, ch, sqrtf(d.x * d.x + d.z * d.z)); }
extern "C" void Actor__GetXZDistanceToOtherActor(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    Vec3f* a = (Vec3f*)(PORT_F(char*, o, 0xc8) + 0x34);
    Vec3f* b = (Vec3f*)(e + 0x34);
    Vec3f d = *a - *b;
    Inline1(d, ch, o);
}

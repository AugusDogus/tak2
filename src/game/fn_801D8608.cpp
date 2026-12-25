#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the distance between the owner's position (+0x34 of its block) and the entry's position (+0x34).
extern "C" void Actor__GetDistanceToOtherActor(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    Vec3f* a = (Vec3f*)(PORT_F(char*, o, 0xc8) + 0x34);
    Vec3f* b = (Vec3f*)(e + 0x34);
    Vec3f d = *a - *b;
    ts_PushFloat(o, ch, d.Length());
}

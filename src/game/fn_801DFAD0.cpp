#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the squared distance between the entry's position (+0x34) and the owner's block position.
extern "C" void GetOtherActorDistanceSquared(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    Vec3f d = PORT_F(Vec3f, e, 0x34) - PORT_F(Vec3f, PORT_F(char*, o, 0xc8), 0x34);
    ts_PushFloat(o, ch, (d * d).Ref().Sum());
}

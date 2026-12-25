#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int ParticleEmitter_Create(char* name, F32* pos, F32* dir, int a, int b, int c, int d, int e, int f);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct V3 { F32 x, y, z; };
// Creates the object named by the channel argument at point P with direction D (both read from the channel) and stores its handle in the channel.
extern "C" void Actor__ParticleEmitterWorldPos(char* o, int ch)
{
    V3 P;
    V3* pp = &P;
    V3 D;
    D.z = ts_PopFloat(o, ch);
    D.y = ts_PopFloat(o, ch);
    D.x = ts_PopFloat(o, ch);
    pp->z = ts_PopFloat(o, ch);
    pp->y = ts_PopFloat(o, ch);
    P.x = ts_PopFloat(o, ch);
    int own;
    char* name = ts_PopString(o, ch, &own);
    int h = ParticleEmitter_Create(name, &P.x, &D.x, 0, 0, 0, 1, 0, -1);
    ts_PushInt(o, ch, h);
    if (own && name) Heap_DeleteArray(name);
}

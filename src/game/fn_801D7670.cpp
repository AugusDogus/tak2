#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int ParticleEmitter_Create(char* name, Vec3f* pos, Vec3f* dir, int a, int b, int c, int d, int e, int f);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Creates the object named by the channel argument at point P (rotated by the 3x3 matrix at +0x40 of the owner's block and moved by +0x34), with direction D, and stores its handle in the channel.
extern "C" void Actor__ParticleEmitterPos(char* o, int ch)
{
    Vec3f P;
    Vec3f* pp = &P;
    Vec3f D;
    D.z = ts_PopFloat(o, ch);
    D.y = ts_PopFloat(o, ch);
    D.x = ts_PopFloat(o, ch);
    pp->z = ts_PopFloat(o, ch);
    pp->y = ts_PopFloat(o, ch);
    P.x = ts_PopFloat(o, ch);
    int own;
    char* name = ts_PopString(o, ch, &own);
    char* blk = PORT_F(char*, o, 0xc8);
    P = P * PORT_F(Mtx33, blk, 0x40);
    P += PORT_F(Vec3f, blk, 0x34);
    int h = ParticleEmitter_Create(name, &P, &D, 0, 0, 0, 1, 0, -1);
    ts_PushInt(o, ch, h);
    if (own && name) Heap_DeleteArray(name);
}

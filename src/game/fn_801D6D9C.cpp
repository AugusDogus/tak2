#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int ParticleEffect_Spawn(char* name, Vec3f* pos, Vec3f* dir, int a, int b, float f1, float f2, int c, float f3, float f4, int e, int f, int g, int h);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct Block { char pad[0x34]; Vec3f pos; Mtx33 rot; };
struct Owner { char pad[0xc8]; GP(Block) block; };
// Spawns the effect named by the channel argument at a point P given in the owner's local frame, pushing it along the direction D (rotated the same way) unless D is zero.
extern "C" void Actor__ParticleEffectPos(Owner* o, int ch)
{
    Vec3f P;
    Vec3f& p = P;
    Vec3f D;
    D.z = ts_PopFloat(o, ch);
    D.y = ts_PopFloat(o, ch);
    D.x = ts_PopFloat(o, ch);
    p.z = ts_PopFloat(o, ch);
    p.y = ts_PopFloat(o, ch);
    P.x = ts_PopFloat(o, ch);
    int own;
    char* name = ts_PopString(o, ch, &own);
    Block* b = o->block;
    P = P * b->rot;
    P += b->pos;
    D = D * b->rot;
    if (D.x == 0.0f && D.y == 0.0f && D.z == 0.0f)
        ParticleEffect_Spawn(name, &P, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    else
        ParticleEffect_Spawn(name, &P, &D, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (own && name) Heap_DeleteArray(name);
}

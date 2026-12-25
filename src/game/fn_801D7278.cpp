#include "port/types.h"
#define VEC_ONE 1.0f
#include "math/vec.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
int ParticleEffect_Spawn(char* name, char* pos, Vec3f* dir, int a, int b, float f1, float f2, int c, float f3, float f4, int e, int f, int g, int h);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Normalises v; false (v unchanged) when it has no length.
inline bool Normalize(Vec3f& v) {
    float l = v.Length();
    if (IsZero(l, VEC_ONE)) return false;
    v *= VEC_ONE / l;
    return true;
}
// Spawns the effect named by the channel argument at the owner's position (+0x34) pushing along the owner's direction (+0x64, normalised; none when it is zero).
extern "C" void Actor__ParticleEffectVel(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    char* blk = PORT_F(char*, o, 0xc8);
    Vec3f v = PORT_F(Vec3f, blk, 0x64);
    if (Normalize(v))
        ParticleEffect_Spawn(name, blk + 0x34, &v, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    else
        ParticleEffect_Spawn(name, blk + 0x34, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (own && name) Heap_DeleteArray(name);
}

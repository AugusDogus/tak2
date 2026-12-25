#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
int ParticleEffect_Spawn(char* name, char* pos, int a, int b, int c, float f1, float f2, int d, float f3, float f4, int e, int f, int g, int h);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Spawns the effect named by the channel argument at the owner's position (+0x34 of its block); frees the name when owned.
extern "C" void Actor__ParticleEffect(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    ParticleEffect_Spawn(name, PORT_F(char*, o, 0xc8) + 0x34, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (own && name) Heap_DeleteArray(name);
}

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int Sfx_Play3DAtPos(int, void*, int);
int ParticleEffect_Spawn(char*, void*, int, int, int, float, float, int, float, float, int, int, int, int);
}
// Play the object's sound (if any) and its animation (if any) at p (owns its literals).
extern "C" void fn_80078084(GP(char)* o, void* p)
{
    char* s = F(char*, o[0], 0x4c);
    int snd = F(int, s, 0x24);
    char* anim = F(char*, s, 0x20);
    if (snd) Sfx_Play3DAtPos(snd, p, 0);
    if (anim) ParticleEffect_Spawn(anim, p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}

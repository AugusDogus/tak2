#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801C0BFC(int, void*, int);
void fn_8028D774(char*, void*, int, int, int, int, float, float, float, float, int, int, int, int);
}
// Play the object's sound (if any) and its animation (if any) at p (owns its literals).
extern "C" void fn_80078084(GP(char)* o, void* p)
{
    char* s = F(char*, o[0], 0x4c);
    int snd = F(int, s, 0x24);
    char* anim = F(char*, s, 0x20);
    if (snd) fn_801C0BFC(snd, p, 0);
    if (anim) fn_8028D774(anim, p, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
}

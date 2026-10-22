#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_8028D774(char* name, char* pos, int a, int b, int c, int d, float f1, float f2, float f3, float f4, int e, int f, int g, int h);
void fn_801BBA44(void* p);   // operator delete[]
}
// Spawns the effect named by the channel argument at the owner's position (+0x34 of its block); frees the name when owned.
extern "C" void fn_801D71E0(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    fn_8028D774(name, PORT_F(char*, o, 0xc8) + 0x34, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    if (own && name) fn_801BBA44(name);
}

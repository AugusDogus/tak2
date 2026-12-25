#include "port/types.h"
#include "game/vtab.h"
extern "C" void Sphere__SetTexture(void* p, int a, int b, int c, int d, int e);
extern "C" void fn_802C8B58(char* o, unsigned i, int a, int b)
{
    if (i > 11) return;
    char* p = (char*)(i * 0x540);
    p += (int)o;
    Sphere__SetTexture(p + 0x348, a, b, 0, 1, 1);
}

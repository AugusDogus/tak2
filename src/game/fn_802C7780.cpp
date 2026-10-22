#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802C7780(char* o, S32* m, int a)
{
    int w0 = m[0];
    void (*fn)(void*, int) = (void (*)(void*, int))m[1];
    if (o && (short)w0) fn(o + (w0 >> 16), a);
}

#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802C77CC(char* o, S32* m)
{
    void (*fn)(void*) = (void (*)(void*))m[1];
    int w0 = m[0];
    if (o && (short)w0) fn(o + (w0 >> 16));
}

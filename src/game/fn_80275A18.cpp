#include "port/types.h"
struct T { U16 count; U16 flags; S32 off[1]; };
extern "C" void Database__FixupPointerArray(T* t)
{
    if ((t->flags & 1) == 0) return;
    t->flags |= 4;
    for (unsigned short i = 0; i < t->count; i++) t->off[i] = (int)t + t->off[i];
}

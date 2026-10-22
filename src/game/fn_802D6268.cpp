#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x4d4]; char b[0x1118]; GP(S32) v15ec; };
extern "C" void fn_802D6268(O* o)
{
    S32* c = o->v15ec;
    if (c == (S32*)((char*)o + 0x4d4)) return;
    o->v15ec = (S32*)*c;
}

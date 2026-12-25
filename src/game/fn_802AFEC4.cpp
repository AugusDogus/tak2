#include "port/types.h"
#include "game/vtab.h"
struct O { char a[8]; U32 fl; S32 v0c; };
extern "C" {
unsigned short Animation__GetLength(int v);
void fn_802AFF58(O* o, unsigned short v);
}
extern "C" void Animation__SetFrameFraction(O* o, float f)
{
    if (o->v0c) {
        if (o->fl & 0x800) {
            unsigned base = Animation__GetLength(o->v0c);
            fn_802AFF58(o, (int)((float)base * f));
        }
    }
}

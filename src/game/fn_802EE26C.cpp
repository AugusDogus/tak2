#include "port/types.h"
#include "game/vtab.h"
extern "C" int EffectHandle__Release(int h);
extern "C" void fn_802EE26C(S32* o)
{
    if (*o) {
        EffectHandle__Release(*o);
        *o = 0;
    }
}

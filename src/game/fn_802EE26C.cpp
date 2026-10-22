#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_8029F9D8(int h);
extern "C" void fn_802EE26C(S32* o)
{
    if (*o) {
        fn_8029F9D8(*o);
        *o = 0;
    }
}

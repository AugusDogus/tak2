#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x24c]; S32 v24c; S32 v250; char b[0x1c]; S32 v270; S32 v274; };
extern "C" void View__ApplyFogEnable(O* o, int on)
{
    if (on) {
        o->v24c = o->v270;
        o->v250 = o->v274;
    } else {
        o->v24c = on;
        o->v250 = on;
    }
}

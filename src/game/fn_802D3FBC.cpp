#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x14]; S32 v14; char b[0x38]; F32 f50; char c[0xc0]; S32 v114; };
extern "C" { extern F32 lbl_803853B8[]; }
extern "C" int Sphere__IsDrawable(O* o)
{
    if (!o->v114) return 0;
    if (o->f50 != lbl_803853B8[0]) {
        int r = 0;
        if (o->v14) r = 1;
        return r;
    }
    return 0;
}

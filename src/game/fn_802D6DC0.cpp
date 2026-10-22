#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x50]; F32 f50; char b[0xc0]; S32 v114; };
extern "C" { extern F32 lbl_80385408[]; }
extern "C" int fn_802D6DC0(O* o)
{
    if (!o->v114) return 0;
    return o->f50 != lbl_80385408[0];
}

#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { char a[0x10]; GP(V) src; char b[0x18]; V p2c; V p38; char c[0x24]; F32 f68; };
extern "C" { extern F32 lbl_80383C74[], lbl_80383C78[]; }
extern "C" void Emitter__ResetEmissionState(Ent* e)
{
    if (e->f68 < lbl_80383C74[0]) e->f68 = lbl_80383C78[0];
    e->p2c = *e->src;
    e->p38 = *e->src;
}

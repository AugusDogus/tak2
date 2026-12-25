#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[0x14]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[4]; U32 v104; char c[8]; U32 v110; };
extern "C" int AnimScript__OpWaitActorReady(O* o, int i, S32* pc)
{
    int hit = 0;
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) { hit = 1; *pc = *pc + 4; }
    unsigned f = o->v104 & 0x10000000;
    if (f) {
        o->s[i]->v14 = 1;
        return 0;
    }
    *pc = *pc - 4;
    if (hit) *pc = *pc - 4;
    o->s[i]->v14 = f;
    return 1;
}

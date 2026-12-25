#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x38]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; S32 vc; char c[0xc]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[0x10]; U32 v104; char c[8]; U32 v110; };
extern "C" { void fn_8026F8BC(void* o, int a); }
extern "C" int AnimScript__OpStopAnimation(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    fn_8026F8BC(o, 0);
    return 0;
}

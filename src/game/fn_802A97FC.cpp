#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x38]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int fn_802A97FC(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    int k = s->b8;
    if (s->v34[k] != 2) {
        int two = 2;
        int idx = k * 4;
        char* t = (char*)s->v30;
        float f = (float)*(S32*)(t + idx);
        *(F32*)(t + idx) = f;
        s->v34[s->b8] = two;
    }
    return 0;
}

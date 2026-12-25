#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x38]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int AnimScript__OpModulo(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    unsigned char k = s->b8;
    s->b8 = k - 1;
    char* t = (char*)s->v30;
    int ob = ((signed char)k) * 4;
    int oa = ((signed char)(k - 1)) * 4;
    int a = *(S32*)(t + oa);
    int b = *(S32*)(t + ob);
    *(S32*)(t + oa) = a % b;
    int one = 1;
    s->v34[s->b8] = one;
    return 0;
}

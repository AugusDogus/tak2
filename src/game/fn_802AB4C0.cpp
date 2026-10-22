#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x14]; U32 cnt; char b[8]; S32 v20; char b2[4]; GP(char) tab; char c[0xc]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x8]; GP(S32) v28; GP(S32) v2c; GP(S32) v30; GP(char) v34; GP(S32) v38; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" {
int fn_80190E70(const char* s);
unsigned fn_801BFEA8(const char* s, int n, int z);
}
extern "C" int fn_802AB4C0(Sl* s, const char* name)
{
    unsigned h = fn_801BFEA8(name, fn_80190E70(name), 0);
    Sl2* p = s->p1c;
    unsigned i = 0;
    if (i < p->cnt) {
        char* t = p->tab;
        unsigned n = p->cnt;
        do {
            if ((int)h == *(S32*)t) return i;
            t += 0x14;
            i++;
        } while (i < n);
    }
    return -1;
}

#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801C0258=0 PPC_FEWVALS=2
struct E { char pad[4]; unsigned char b4; char pad1[0x13]; S32 f18; };
struct O { char pad[0xf0]; GP(E) tab[3]; };
extern "C" {
extern char lbl_803831D4[];
int fn_801C0258(int);
int fn_80273AA0(int, int, int);
int fn_80274F60(int, char*, int, int);
void fn_801C0230(int, int);
void fn_802A5430(O*, int, int);
int fn_80273E4C(int, void*);
}
extern "C" int fn_802A5348(O* o, unsigned idx, int name, int a, int flag)
{
    int h = fn_801C0258(name);
    if (!h) {
        int r = fn_80273AA0(name, 0, 0);
        if (!r) return 0;
        h = fn_80274F60(a, lbl_803831D4, r, 0);
        fn_801C0230(h, name);
        if (!h) return 0;
    }
    if (!flag) return 1;
    int buf;
    fn_802A5430(o, idx, h);
    int v = fn_80273E4C(name, &buf);
    o->tab[idx]->f18 = v;
    if (idx <= 2) o->tab[idx]->b4 |= 2;
    return 1;
}

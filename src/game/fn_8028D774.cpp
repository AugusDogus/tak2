#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#include "game/vtab.h"
struct S { char a[0x52c]; S32 on; S32 off; };
extern "C" {
extern S lbl_803D62B4;
int fn_8028D0C0(int a, S32* o1, S32* o2);
void fn_8028D870(int a, int b, int c, int d, int e, int f, float x, float y, float z, int g, int h, float w, int i, int j, int k, int l);
}
extern "C" int fn_8028D774(int a, int b, int c, int d, int e, float x, float y, int f, float z, float w, int g, int h, int s1, int s2)
{
    S* s = &lbl_803D62B4;
    if (!s->on) return 1;
    if (s->off) return 1;
    int o1;
    int o2;
    if (!fn_8028D0C0(a, &o1, &o2)) return 0;
    fn_8028D870(o1, o2, b, c, d, e, x, y, z, f, g, w, h, s1, s2, 0);
    return 1;
}

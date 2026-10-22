#include "port/types.h"
#include "game/vtab.h"
struct Ent { S32 id; char a[0x88]; S32 p8c; S32 h90; S32 p94; };
struct N { GP(N) next; S32 k; char a[0x10]; S32 cnt; };
extern "C" {
extern char lbl_803D6D2C[];
Ent* fn_8029E898(void);
void fn_801BBC00(void* l, void* p);
void fn_8029D664(int h, int a, float f);
}
extern "C" int fn_8029D534(int a, int b, float f)
{
    Ent* e = fn_8029E898();
    if (!e) return 0;
    fn_801BBC00(lbl_803D6D2C, e);
    int z = 0;
    int one = 1;
    PORT_F(S32, e, 4) = a;
    PORT_F(S32, e, 0x18) = z;
    PORT_F(S32, e, 0x8c) = one;
    if (b) fn_8029D664(e->h90, b, f);
    return e->h90;
}

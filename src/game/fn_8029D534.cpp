#include "port/types.h"
#include "game/vtab.h"
struct Ent { S32 id; char a[0x88]; S32 p8c; S32 h90; S32 p94; };
struct N { GP(N) next; S32 k; char a[0x10]; S32 cnt; };
extern "C" {
extern char lbl_803D6D2C[];
Ent* ShadowMgr__AllocEntry(void);
void SList__PushFront(void* l, void* p);
int fn_8029D664(int h, int a, float f);
}
extern "C" int ShadowMgr__CreateShadow(int a, int b, float f)
{
    Ent* e = ShadowMgr__AllocEntry();
    if (!e) return 0;
    SList__PushFront(lbl_803D6D2C, e);
    int z = 0;
    int one = 1;
    PORT_F(S32, e, 4) = a;
    PORT_F(S32, e, 0x18) = z;
    PORT_F(S32, e, 0x8c) = one;
    if (b) fn_8029D664(e->h90, b, f);
    return e->h90;
}

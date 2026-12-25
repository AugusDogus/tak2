#include "port/types.h"
#include "game/vtab.h"
struct Ent { S32 id; U32 fl; F32 f8; char a[0xc]; GP(void) p18; S32 v1c; };
extern "C" {
extern F32 lbl_80383D40[];
void fn_802F8504(void);
int EffectHandle__Release(void* p);
}
extern "C" void Fade__Kill(Ent* e)
{
    float k = lbl_80383D40[0];
    if (e->f8 == k) return;
    unsigned fl = e->fl;
    e->f8 = k;
    if (fl & 0x10) fn_802F8504();
    fl = e->fl;
    if (fl & 0x40) {
        if (e->p18) {
            EffectHandle__Release(e->p18);
            e->p18 = 0;
            e->v1c = 0;
        }
    } else {
        e->fl = fl | 0x80;
    }
}

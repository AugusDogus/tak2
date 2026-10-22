#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
extern "C" {
extern F32 lbl_80383BA4[];
extern char lbl_803D6414[], lbl_803D62D4[], lbl_803D62C4[];
void fn_80294BF0(void* o);
void fn_801B791C(void* l, void* p);
void fn_801B79F0(void* l, void* p);
}
struct Ent2 { U32 id; U32 fl; S32 k; char a[0x24]; F32 f30; char b[0x80]; GP(void) o; GFN(void, cb, (void*, unsigned)); GP(void) arg; };
extern "C" void fn_80291B40(Ent2* e)
{
    if (e->o) fn_80294BF0(e->o);
    if (e->cb) e->cb(e->arg, e->id);
    float t = e->f30;
    float k = lbl_80383BA4[0];
    e->id = 0;
    if (t > k) fn_801B791C(lbl_803D6414 + e->k * 16, e);
    else fn_801B791C(lbl_803D62D4 + e->k * 16, e);
    fn_801B79F0(lbl_803D62C4, e);
    e->fl = 0;
}

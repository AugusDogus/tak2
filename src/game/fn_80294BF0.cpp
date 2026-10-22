#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0xbc]; GP(void) p; char b[0x48]; };
struct S { char a[0x430]; GP(Ent) tab; };
extern "C" {
extern S lbl_803D62B4;
void fn_801BAC74(void* p);
void fn_801BBB44(void* l, void* p);
void fn_801BBC00(void* l, void* p);
}
extern "C" int fn_80294BF0(unsigned h)
{
    S* s = &lbl_803D62B4;
    Ent* e = &s->tab[h >> 16];
    if (e->id != h) return 0;
    int z = 0;
    e->id = z;
    if (e->fl & 0x200) {
        fn_801BAC74(e->p);
        e->p = 0;
    }
    fn_801BBB44((char*)s + 0x440, e);
    fn_801BBC00((char*)s + 0x434, e);
    return 1;
}

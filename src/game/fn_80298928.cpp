#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0xa0]; U32 id; };
struct S { GP(Ent) tab; char a[0xc]; char l1[0xc]; };
extern "C" {
extern S lbl_803D6F58;
void fn_801BBB44(void* l, void* p);
void fn_801BBC00(void* l, void* p);
}
extern "C" void fn_80298928(unsigned h)
{
    S* s = &lbl_803D6F58;
    Ent* e = &s->tab[h >> 16];
    if (e->id == h) {
        e->id = 0;
        fn_801BBB44((char*)s + 0x10, e);
        fn_801BBC00((char*)s + 4, e);
    }
}

#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0xa0]; U32 id; };
struct S { GP(Ent) tab; char a[0xc]; char l1[0xc]; };
extern "C" {
extern S lbl_803D6F58;
void SList__Remove(void* l, void* p);
void SList__PushFront(void* l, void* p);
}
extern "C" void ReflectionMgr__FreeEntry(unsigned h)
{
    S* s = &lbl_803D6F58;
    Ent* e = &s->tab[h >> 16];
    if (e->id == h) {
        e->id = 0;
        SList__Remove((char*)s + 0x10, e);
        SList__PushFront((char*)s + 4, e);
    }
}

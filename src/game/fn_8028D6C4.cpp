#include "port/types.h"
#include "game/vtab.h"
struct Ent { S16 idx; U16 gen; S32 a; char d[0xb0]; S16 v; char e[0x56]; };
struct S { char a[0x430]; GP(Ent) tab; char b[0x3c]; U16 gen; };
extern "C" {
extern char lbl_803D66E8[];
extern S gParticleSystem;
Ent* fn_801BBBB8(void* l);
void SList__PushFront(void* l, void* p);
}
extern "C" Ent* Emitter__AllocEntry(int v)
{
    Ent* e = fn_801BBBB8(lbl_803D66E8);
    if (!e) return 0;
    e->a = 0;
    S* s = &gParticleSystem;
    e->idx = e - s->tab;
    unsigned short n = s->gen++;
    e->gen = n;
    if (*(S32*)e == 0) {
        n = s->gen++;
        e->gen = n;
    }
    e->v = v;
    SList__PushFront((char*)s + 0x440, e);
    return e;
}

#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "math/vec.h"
// Bit-flag value type (user copy ctor => results go through stack temporaries).
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    Flags operator~() const { Flags r; r.v = ~v; return r; }
};
struct Def { F32 life; char pad4[0x4c - 4]; GFN(void, init, (char*)); };
struct Vec3 : Vec3f {
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct Actor {
    char pad0[0x14]; Flags f14; char pad18[4]; Flags f1c; char pad20[8]; S32 id; char pad2c[8];
    Vec3 pos; char pad40[0xa0 - 0x40]; S32 ha0; char pada4[0x34c - 0xa4]; GP(GP(S32)) kind; char pad350[0x360 - 0x350];
    F32 end, start, f368; GP(Def) def; S32 f370, f374, f378; char pad37c[0x3b8 - 0x37c];
    Vec3 home; char pad3c4[0x3d4 - 0x3c4]; Flags hit; S32 f3d8, f3dc; Vec3 vel; char pad3ec[0x41c - 0x3ec];
    F32 f41c; S32 f420, f424; F32 f428; char pad42c[0x44c - 0x42c]; S32 f44c, f450, f454, f458, f45c, f460; char pad464[8];
    Vec3 f46c;
};
extern "C" {
extern F32 lbl_803D5280[];
extern S32 lbl_80404F7C;
extern const Flags lbl_80405BF8, lbl_80405C0C, lbl_80405C24;
void fn_80083D64(Actor*, void*, void*, void*);
void fn_80239CBC(int);
}
// Common actor setup: definition, timers, id, position, cleared state, type flags, definition init hook.
extern "C" void fn_80078404(Actor* o, void* a, void* b, Def* c, void* d, int e, Vec3* f)
{
    fn_80083D64(o, a, b, d);
    o->def = c;
    o->start = lbl_803D5280[0];
    o->end = c ? o->start + c->life : 0.0f;
    o->f368 = 0.0f;
    if (lbl_80404F7C) {
        o->f374 = lbl_80404F7C;
        o->id = lbl_80404F7C;
        lbl_80404F7C = 0;
    } else {
        o->f374 = e;
        o->id = e;
    }
    o->f378 = 0;
    o->pos = *f;
    o->home = o->pos;
    o->vel.Zero();
    o->f3dc = 0;
    o->f46c.Zero();
    o->f3d8 = 1;
    o->f41c = 0.0f;
    o->f420 = 0;
    o->f424 = 0;
    o->f45c = 0;
    o->f460 = 0;
    o->f44c = 0;
    o->f450 = 0;
    o->f428 = 0.0f;
    o->f454 = 1;
    o->f458 = 0;
    if (o->ha0) fn_80239CBC(o->ha0);
    o->f14 = ~(lbl_80405C0C | lbl_80405BF8);
    if (**o->kind == -1 || **o->kind == 0x4c) o->hit = lbl_80405C24 | lbl_80405C0C;
    else o->hit = lbl_80405C24;
    o->f1c = o->hit;
    if (o->def->init) o->def->init((char*)o);
}
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=0xffffffff,0x80404F7C=5,a4+0=0x3f800000,a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=0xffffffff,0x80404F7C=5,0x92700000=0x3f800000,0x9270004c=0 PPC_ARGS=a4=0x92700000,a6=9
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=0x4c,0x80404F7C=0,a1+0xa0=3,a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=0x4c,0x80404F7C=0,a1+0xa0=3,0x9270004c=0 PPC_ARGS=a4=0x92700000,a6=9
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=7,0x80404F7C=0 PPC_ARGS=a4=0,a6=9

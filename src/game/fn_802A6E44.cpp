#include "port/types.h"
struct T { char pad[0x20]; GP(U32) p20; };
struct T2 { char pad[0x38]; S32 f38; };
struct Ob { char pad[8]; unsigned char b8; char pad2[1]; U16 ha; U32 c0c; S32 c10; char pad3[0x8]; GP(T) p1c; char pad4[0x10]; GP(U32) p30; };
extern "C" int fn_802A6E44(char* o, int k, S32* cnt) {
    GP(Ob)* tb = (GP(Ob)*)(o + 0xf0);
    Ob* e = tb[k];
    if (e) { if (((T2*)e->p1c)->f38) *cnt = *cnt + 4; }
    unsigned char b = e->b8;
    e->b8 = b - 1;
    unsigned v = e->p30[(signed char)b];
    Ob* e2 = tb[k];
    unsigned off = (v >> 6) & 0x3fc;
    U32* t = (U32*)(e2 ? (char*)e2->p1c->p20 + off : (char*)off);
    unsigned val = *t;
    Ob* e3 = tb[k];
    unsigned r = e3 ? (unsigned)((char*)e3->p1c->p20 + val) : val;
    e3->c0c = r;
    tb[k]->c10 = 0;
    tb[k]->ha = v;
    return 0;
}

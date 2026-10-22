#include "port/types.h"
struct S { U16 h0; char pad[0x10 - 2]; F32 f10, f14, f18, f1c, f20, f24, f28, f2c; S32 i30; unsigned char b34, b35, b36, b37; };
struct R { char pad[2]; unsigned char b2; };
struct O {
    char pad[8];
    U32 f8;
    GP(void) p0c;
    char pad2[0x30 - 0x10];
    F32 f30;
    S32 i34, i38;
    char pad3[0x48 - 0x3c];
    F32 f48; S32 i4c; F32 f50, f54; S32 i58; F32 f5c, f60; S32 i64; F32 f68; S32 i6c, i70; F32 f74, f78;
    GP(S32) p7c; GP(S32) p80; GP(S32) p84; GP(S32) p88; GP(S32) p8c; GP(S32) p90; GP(S32) p94;
    F32 f98;
};
extern "C" {
extern F32 lbl_80384048[];
extern F32 lbl_8038404C[];
R* fn_8028E860(void*, int);
void fn_802A1BE4(O*, S*);
void* fn_801BA0CC(int, int);
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_8028E860=0x92300000 PPC_POKE=0x92100000=0x00050000,0x92100010=0x3f000000,0x92100014=0x3f800000,0x92100018=0x40000000,0x9210001c=0x3f400000,0x92100020=0x3e800000,0x92100024=0x3fc00000,0x92100028=0x40200000,0x9210002c=0x40600000,0x92100030=3,0x92100034=0x01020304,0x92300000=0x00000a00,0x92000008=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_8028E860=0x92300000 PPC_POKE=0x92100000=0x00050000,0x92100010=0x3f000000,0x92100014=0xbf800000,0x92100018=0x40000000,0x9210001c=0x3f400000,0x92100020=0x3e800000,0x92100024=0x3fc00000,0x92100028=0x40200000,0x9210002c=0x40600000,0x92100030=2,0x92100034=0x01020304,0x92300000=0x00000000,0x92000008=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_8028E860=0x92300000 PPC_POKE=0x92100000=0x00050000,0x92100010=0x3f000000,0x92100014=0x40400000,0x92100018=0x3f800000,0x9210001c=0x3f400000,0x92100020=0x3f800000,0x92100024=0x3fc00000,0x92100028=0x40200000,0x9210002c=0x40600000,0x92100030=1,0x92100034=0x01020304,0x92300000=0x00003300,0x92000008=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RET=fn_8028E860=0x92300000 PPC_POKE=0x92100000=0x00050000,0x92100010=0x3f000000,0x92100014=0x00000000,0x92100018=0x3f800000,0x9210001c=0x3f400000,0x92100020=0x3f000000,0x92100024=0x3fc00000,0x92100028=0x40200000,0x9210002c=0x40600000,0x92100030=4,0x92100034=0x01020304,0x92300000=0x00000000,0x92000008=0xffffffff
// ppcdiff-plain: off random envelope values give endless countdown loops (step <= 0 or huge start); steered runs use bounded values
extern "C" void fn_802A19BC(O* o, S* s) {
    o->f48 = s->f10;
    o->i4c = s->b34;
    o->f50 = s->f14;
    o->f54 = s->f18;
    o->i58 = s->b35;
    o->f5c = s->f1c;
    o->f60 = s->f28;
    o->i64 = s->b36;
    o->f68 = s->f2c;
    o->i6c = s->b37;
    o->i70 = s->i30;
    o->f74 = s->f20;
    o->f78 = s->f24;
    R* r = fn_8028E860(o->p0c, s->h0);
    float t = o->f50 / o->f54 + (float)r->b2 * lbl_80384048[0];
    o->i38 = o->i70;
    if (t > lbl_8038404C[0]) {
        int n = o->i70;
        int acc = n;
        do {
            t = t - o->f74;
            acc += n;
        } while (t > lbl_8038404C[0]);
        o->i38 = acc;
    }
    fn_802A1BE4(o, s);
    o->p7c = (S32*)fn_801BA0CC(o->i38 * 4, 8);
    o->p80 = (S32*)fn_801BA0CC(o->i38 * 4, 8);
    o->p84 = (S32*)fn_801BA0CC(o->i38 * 4, 8);
    o->p88 = (S32*)fn_801BA0CC(o->i38 * 4, 8);
    o->p8c = (S32*)fn_801BA0CC(o->i38 * 4, 8);
    o->p90 = (S32*)fn_801BA0CC(o->i38 * 4, 8);
    o->p94 = (S32*)fn_801BA0CC(o->i38 * 4, 8);
    o->f98 = lbl_8038404C[0];
    o->f8 = o->f8 & ~7u;
    o->i34 = 0;
    o->f30 = lbl_8038404C[0];
}

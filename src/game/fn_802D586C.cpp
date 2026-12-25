#include "math/vec.h"
struct W { char d[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void A();
    virtual void B();
};
struct Rgba { U8 r, g, b, a; };
struct QuadUV { S32 d[8]; };
struct QuadPtrs { GP(Vec3f) pos; GP(QuadUV) uv; GP(Rgba) col; GP(void) nrm; };
struct O {
    char pad[0x14]; S32 i14; char pad1[0x118 - 0x18]; S32 i118; U8 b11c; S8 b11d, b11e;
    char pad2[0x168 - 0x11f]; GP(S32) a168; S32 pad16c; GP(S32) a170; S32 n174;
};
extern "C" {
float GetScreenWidthF(void);
float GetScreenHeightF(void);
int EffectHandle__SelectTextureSet(int);
int EffectHandle__GetInfo(int, int, GP(Vec3f)*, GP(QuadUV)*, GP(Rgba)*);   // out a3=1 a4=1 a5=1
int EffectHandle__GetPriority(int);
int EffectHandle__SetPriority(int, int);
int EffectHandle__ClearFrontPriority(int);
}
extern "C" void fn_802D586C(W* w)
{
    O* o = (O*)w;
    if (o->i118 == 0) {
        w->B();
        return;
    }
    if (o->a170 == 0) {
        w->A();
        if (o->a170 == 0) return;
    }
    float sx = 1.0f / GetScreenWidthF();
    float sy = 1.0f / GetScreenHeightF();
    EffectHandle__SelectTextureSet(o->i14);
    for (int i = 0; i < o->n174; i++) {
        if (o->a168[i] && o->a170[i]) {
            QuadPtrs s, d;
            EffectHandle__GetInfo(o->a168[i], 0, &s.pos, &s.uv, &s.col);
            EffectHandle__GetInfo(o->a170[i], 0, &d.pos, &d.uv, &d.col);
            *d.uv = *s.uv;
            for (int j = 0; j < 4; j++) {
                d.pos[j].Set(o->b11d * sx + s.pos[j].x, o->b11e * sy + s.pos[j].y, s.pos[j].z);
                d.col[j].a = s.col[j].a * o->b11c / 255;
            }
            EffectHandle__SetPriority(o->a170[i], (U16)(EffectHandle__GetPriority(o->a168[i]) - 1));
            EffectHandle__ClearFrontPriority(o->a170[i]);
        }
    }
}

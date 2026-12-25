#include "port/types.h"
struct Vec3 { F32 x, y, z; Vec3() {} };
struct Vec2 { F32 x, y; Vec2() {} };
struct Frame { char pad[8]; U16 tex; char pad0a[4]; U16 n; };   // 0x10
struct TexSet { char pad[0x30]; GP(Frame) frames; };
struct Rec;
struct WidgetBase {
    char pad[0x10];
    GP(TexSet) tex;                      // +0x10
    GP(Rec) set;                         // +0x14
    S32 idx;                             // +0x18 image (0x12345678 = none)
    char pad1c[0x14c];
    GP(S32) sprites;                     // +0x168 sprite handles
    S32 nSprites;                        // +0x16c
    char pad170[8];
    GP(TexSet) cacheTex;                 // +0x178
    GP(Rec) cacheSet;                    // +0x17c
    S32 cacheIdx;                        // +0x180
    char pad184[0x14];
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
    virtual void SetSpriteCount(int);    // +0x2d8
};
extern "C" {
extern S32 lbl_803DB038[];               // quad colours
int EffectHandle__SelectTextureSet(Rec*);                   // select sprite texture set
int EffectHandle__Release(int);                    // destroy sprite
int fn_8029F2E4(int, int, int, int, Vec3*, Vec2*, S32*, int);   // create sprite
int EffectHandle__SetFlags(int, int);
void fn_802D5E18(WidgetBase*);
}
// Rebuild the widget's sprites when its texture set or image changed (one per animation frame).
extern "C" void fn_802D4F08(WidgetBase* w)
{
    if (w->sprites && w->sprites[0] && w->cacheSet == w->set && w->cacheIdx == w->idx) return;
    static Vec3 pos[4];
    static Vec2 uv[4];
    if (w->set) {
        EffectHandle__SelectTextureSet(w->set);
        if (w->tex) {
            if (!w->tex->frames || w->idx == 0x12345678) {
                w->SetSpriteCount(1);
                if (w->sprites[0]) EffectHandle__Release(w->sprites[0]);
                w->sprites[0] = fn_8029F2E4(w->idx, 0, 0, 0, pos, uv, lbl_803DB038, -1);
                if (w->sprites[0]) EffectHandle__SetFlags(w->sprites[0], 0);
            } else {
                w->SetSpriteCount(w->tex->frames[w->idx].n + 1);
                for (int i = 0; i < w->nSprites; i++) {
                    if (w->sprites[i]) EffectHandle__Release(w->sprites[i]);
                    w->sprites[i] = fn_8029F2E4(w->tex->frames[w->idx + i].tex, 0, 0, 0, pos, uv, lbl_803DB038, -1);
                    if (w->sprites[i]) EffectHandle__SetFlags(w->sprites[i], 0);
                }
            }
            w->cacheTex = w->tex;
            w->cacheSet = w->set;
            w->cacheIdx = w->idx;
        }
    }
    fn_802D5E18(w);
}

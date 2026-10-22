#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Menu widget (vptr +0x198); slot names are guesses from the arguments (see widget.h for the
// names used elsewhere: this class only lists the slots this function calls).
struct Wd {
    char data[0x198];
    virtual void s0();
    virtual void Init(int tex, int id, int, int, int);   // +0x10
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
    virtual void SetSize(float w, float h);   // +0x80
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void SetPos(float x, float y);   // +0xb0
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void SetV100(float, float, float, float);   // +0x100
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void SetV120(float, float, float, float);   // +0x120
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void SetV160(float, float, float, float);   // +0x160
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void SetFlags(int);   // +0x190
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void SetV1c0(int);   // +0x1c0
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
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void SetV3f8(float);   // +0x3f8
};
struct Spr;
extern "C" {
extern GP(char) lbl_80404F64;
extern char lbl_8035144C[], lbl_8035159C[], lbl_803515AC[], lbl_803515B8[], lbl_8034CFD4[],
    lbl_803515BC[], lbl_803515C4[];
void fn_80061688(char*);
void fn_8006172C(char*);
void fn_80061500(char*);
void fn_80061614(char*);
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
void fn_802C7000(char*);                 // clear keys
void fn_802C6DA8(char*, float, float);
void fn_802D19DC(char*, int);
void fn_800612EC(char* self, Spr* icon, int id, Spr* label, float size, float x, float y,
                 float a, float b, float w, float c);
// non-virtual sprite/text calls (the original calls these directly)
void fn_802D24E4(char*, int tex, int id, int, int, int);   // init
void fn_802D309C(char*, float, float);   // anchor
void fn_802D3024(char*, float, float);   // position
void fn_802D3004(char*, float, float);   // position (pixels)
void fn_802D3010(char*, F32*, F32*);   // get position; out a2=1 a3=1
void fn_802D3198(char*, float);          // width
void fn_802D31A0(char*, float);          // height
void fn_802D3130(char*, float, float);   // size
void fn_802D30C8(char*, float, float);   // scale
void fn_802D30D4(char*);
void fn_802D31EC(char*, float);          // rotation
void fn_802D3284(char*, float);
void fn_802D31F4(char*, int);            // flags
void fn_802D32EC(char*, float, float, float, float);
void fn_802D348C(char*, float);
void fn_802D3E30(char*);
void fn_802D3EAC(char*);
float fn_802D405C(char*);
void fn_802D7018(char*, const char*);    // text
void fn_802D89C8(char*, float, float, float, float, float);
void fn_802D8B10(char*, float);
void fn_802D8B20(char*, float);
}
static inline int Tex(int off) { return F(int, F(char*, lbl_80404F64, 0x388c), off); }
static inline Wd* W(char* self, int off) { return (Wd*)(self + off); }
#define SW fn_802D2388()
#define SH fn_802D23D4()

// Menu screen setup: reset state (level index from the game, or -1 past 23), build the
// background, the four corner sprites (0x2940.., stride 0x19c), title, two rows of three
// icon+label entries, captions, arrows around the selected entry, and the dialog box.
extern "C" void fn_80061884(char* self)
{
    F(int, self, 0x3e7c) = 0;
    F(float, self, 0x3e84) = 0.0f;
    F(int, self, 0x3e80) = 0;
    F(int, self, 0x1a0) = F(int, F(char*, lbl_80404F64, 0x3a0), 4);
    if (F(int, self, 0x1a0) > 0x17) F(int, self, 0x1a0) = -1;
    F(int, self, 0x1a4) = 0;
    F(int, self, 0x1ac) = 30;
    fn_80061688(self);
    fn_8006172C(self);
    fn_80061500(self);
    fn_80061614(self);
    F(int, self, 0x1b4) = 0;
    for (int i = 2; i >= 0; i--) F(int, self, 0x1b8 + i * 4) = 0;
    F(int, self, 0x1c4) = 0;
    float sw = SW, sh = SH;
    Wd* me = W(self, 0);
    me->Init(Tex(0x19c), 0x12345678, 0, 1, 1);
    me->SetPos(0.0f, 0.0f);
    me->SetSize(sw, sh);
    me->SetV100(0.0f, 0.0f, 0.0f, 0.4f);
    me->SetV120(0.0f, 0.0f, 0.0f, 0.4f);
    me->SetFlags(0x7000);
    me->SetV1c0(0);
    fn_802C7000(F(char*, self, 0x164) + 0x304);
    fn_802C7000(F(char*, self, 0x164) + 0x334);
    fn_802C7000(F(char*, self, 0x164) + 0x364);
    fn_802C7000(F(char*, self, 0x164) + 0x394);
    fn_802C6DA8(F(char*, self, 0x164) + 0x304, 0.0f, 0.2f);
    fn_802C6DA8(F(char*, self, 0x164) + 0x334, 0.0f, 0.2f);
    fn_802C6DA8(F(char*, self, 0x164) + 0x364, 0.0f, 0.2f);
    fn_802C6DA8(F(char*, self, 0x164) + 0x394, 0.0f, 0.2f);
    fn_802C6DA8(F(char*, self, 0x164) + 0x304, 1.0f, 1.0f);
    fn_802C6DA8(F(char*, self, 0x164) + 0x334, 1.0f, 1.0f);
    fn_802C6DA8(F(char*, self, 0x164) + 0x364, 1.0f, 1.0f);
    fn_802C6DA8(F(char*, self, 0x164) + 0x394, 1.0f, 1.0f);
    fn_802D19DC(F(char*, self, 0x164), 0);
    // corner sprites
    W(self, 0x2940)->Init(Tex(0x1a8), 4, 0, 1, 1);
    W(self, 0x2940)->SetPos(0.0f, 0.0f);
    W(self, 0x2adc)->Init(Tex(0x1a8), 4, 0, 1, 1);
    W(self, 0x2adc)->SetPos(0.5f, 0.0f);
    W(self, 0x2adc)->SetV160(1.0f, 0.0f, 0.0f, 1.0f);
    W(self, 0x2c78)->Init(Tex(0x1a8), 4, 0, 1, 1);
    W(self, 0x2c78)->SetPos(0.0f, 0.5f);
    W(self, 0x2c78)->SetV160(0.0f, 1.0f, 1.0f, 0.0f);
    W(self, 0x2e14)->Init(Tex(0x1a8), 4, 0, 1, 1);
    W(self, 0x2e14)->SetPos(0.5f, 0.5f);
    W(self, 0x2e14)->SetV160(1.0f, 1.0f, 0.0f, 0.0f);
    for (int i = 0; i < 4; i++) {
        Wd* c = W(self, 0x2940 + i * 0x19c);
        float w = SW * 0.5f;
        c->SetSize(w, SH * 0.5f);
        c->SetFlags(0x7001);
    }
    // title
    char* t = self + 0x2fb0;
    fn_802D24E4(t, Tex(0x1a8), 10, 0, 1, 1);
    fn_802D309C(t, 0.5f, 0.0f);
    fn_802D3024(t, 0.5f, 0.325f);
    fn_802D3198(t, SW * 0.6f);
    fn_802D31A0(t, SH * 0.5f);
    fn_802D31F4(t, 0x7001);
    // two rows of entries
    const float k1 = 0.45454545f, k2 = 0.22222222f;
    fn_800612EC(self, (Spr*)(self + 0x8d8), 7, (Spr*)(self + 0xa74), 1.2f, k1 * 0.69f, 0.22f, 50.0f, -4.0f, 0.0f, 0.5f);
    fn_800612EC(self, (Spr*)(self + 0x550), 8, (Spr*)(self + 0x6ec), 1.2f, k1 * 1.09f, 0.22f, 50.0f, -4.0f, 0.0f, 0.5f);
    fn_800612EC(self, (Spr*)(self + 0x1c8), 9, (Spr*)(self + 0x364), 1.2f, k1 * 1.49f, 0.22f, 50.0f, -4.0f, 0.0f, 0.5f);
    fn_800612EC(self, (Spr*)(self + 0x1370), 7, (Spr*)(self + 0x150c), 0.9f, k2 * 1.4f, 0.55f, 45.0f, -3.0f, 0.0f, 0.5f);
    fn_800612EC(self, (Spr*)(self + 0xfe8), 8, (Spr*)(self + 0x1184), 0.9f, 0.5f, 0.55f, 45.0f, -3.0f, 0.0f, 0.5f);
    fn_800612EC(self, (Spr*)(self + 0xc60), 9, (Spr*)(self + 0xdfc), 0.9f, k2 * 3.1f, 0.55f, 45.0f, -3.0f, 0.0f, 0.5f);
    // captions
    char* c1 = self + 0x16f8;
    fn_802D3024(c1, 0.5f, 0.55f - 0.14f);
    fn_802D89C8(c1, 32.0f, -1.0f, 0.0f, 0.0f, 0.0f);
    fn_802D309C(c1, 0.5f, 0.5f);
    fn_802D3EAC(c1);
    fn_802D31F4(c1, 0x7006);
    fn_802D8B20(c1, 0.5f);
    W(self, 0x16f8)->SetV3f8(SW * 0.54f);
    fn_802D7018(c1, lbl_8035144C);
    char* c2 = self + 0x18e4;
    fn_802D3024(c2, 0.5f, 0.7f);
    fn_802D89C8(c2, 25.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    fn_802D309C(c2, 0.5f, 0.5f);
    fn_802D3EAC(c2);
    fn_802D31F4(c2, 0x7008);
    fn_802D8B20(c2, 0.5f);
    W(self, 0x18e4)->SetV3f8(SW * 0.54f);
    // left/right arrows with their labels
    char* a = self + 0x314c;
    fn_802D24E4(a, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(a);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D3024(a, 0.25f, 0.84f);
    fn_802D31EC(a, -90.0f);
    fn_802D31F4(a, 0x7009);
    a = self + 0x32e8;
    fn_802D24E4(a, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(a);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D3024(a, 0.75f, 0.84f);
    fn_802D31EC(a, 90.0f);
    fn_802D31F4(a, 0x7009);
    a = self + 0x1ad0;
    fn_802D3024(a, 0.29f, 0.84f);
    fn_802D89C8(a, 25.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    fn_802D309C(a, 0.0f, 0.5f);
    fn_802D3EAC(a);
    fn_802D31F4(a, 0x700a);
    fn_802D7018(a, lbl_8035159C);
    a = self + 0x1cbc;
    fn_802D3024(a, 0.71f, 0.84f);
    fn_802D89C8(a, 25.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    fn_802D309C(a, 1.0f, 0.5f);
    fn_802D3EAC(a);
    fn_802D31F4(a, 0x700a);
    fn_802D7018(a, lbl_803515AC);
    // button hints: icon + label, three times
    a = self + 0x1ea8;
    fn_802D24E4(a, Tex(0x19c), 23, 0, 1, 1);
    fn_802D30D4(a);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D3024(a, 0.1f, 0.9f);
    fn_802D31F4(a, 0x700b);
    a = self + 0x2044;
    fn_802D3024(a, 0.14f, 0.9f);
    fn_802D89C8(a, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802D309C(a, 0.0f, 0.5f);
    fn_802D3EAC(a);
    fn_802D31F4(a, 0x700b);
    fn_802D7018(a, lbl_803515B8);
    a = self + 0x2230;
    fn_802D24E4(a, Tex(0x19c), 22, 0, 1, 1);
    fn_802D30D4(a);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D3024(a, 0.9f, 0.9f);
    fn_802D31F4(a, 0x700b);
    a = self + 0x23cc;
    fn_802D3024(a, 0.9f - 0.04f, 0.9f);
    fn_802D89C8(a, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802D309C(a, 1.0f, 0.5f);
    fn_802D3EAC(a);
    fn_802D31F4(a, 0x700b);
    fn_802D7018(a, lbl_8034CFD4);
    a = self + 0x25b8;
    fn_802D24E4(a, Tex(0x19c), 25, 0, 1, 1);
    fn_802D30D4(a);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D3024(a, 0.43f, 0.9f);
    fn_802D31F4(a, 0x700b);
    a = self + 0x2754;
    fn_802D3024(a, 0.43f + 0.04f, 0.9f);
    fn_802D89C8(a, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802D309C(a, 0.0f, 0.5f);
    fn_802D3EAC(a);
    fn_802D31F4(a, 0x700b);
    fn_802D7018(a, lbl_803515BC);
    // four arrows around entry 0xc60 (70 pixels away)
    float x, y;
    a = self + 0x3620;
    fn_802D24E4(a, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(a);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D30C8(a, 0.7f, 0.7f);
    fn_802D31F4(a, 0x700b);
    fn_802D3010(self + 0xc60, &x, &y);   // out a2=1 a3=1
    fn_802D3004(a, x, y - 70.0f);
    a = self + 0x37bc;
    fn_802D24E4(a, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(a);
    fn_802D3284(a, 180.0f);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D30C8(a, 0.7f, 0.7f);
    fn_802D31F4(a, 0x700b);
    fn_802D3010(self + 0xc60, &x, &y);   // out a2=1 a3=1
    fn_802D3004(a, x, y + 70.0f);
    fn_802D31EC(a, 180.0f);
    a = self + 0x3958;
    fn_802D24E4(a, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(a);
    fn_802D3284(a, -90.0f);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D30C8(a, 0.7f, 0.7f);
    fn_802D31F4(a, 0x700b);
    fn_802D3010(self + 0xc60, &x, &y);   // out a2=1 a3=1
    fn_802D3004(a, x - 70.0f, y);
    fn_802D31EC(a, 270.0f);
    a = self + 0x3af4;
    fn_802D24E4(a, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(a);
    fn_802D3284(a, 90.0f);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D30C8(a, 0.7f, 0.7f);
    fn_802D31F4(a, 0x700b);
    fn_802D3010(self + 0xc60, &x, &y);   // out a2=1 a3=1
    fn_802D3004(a, x + 70.0f, y);
    fn_802D31EC(a, 90.0f);
    // tilted banner
    a = self + 0x3c90;
    fn_802D3024(a, 0.5f, 0.55f);
    fn_802D89C8(a, 140.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802D309C(a, 0.5f, 0.5f);
    fn_802D31F4(a, 0x7004);
    fn_802D348C(a, 0.5f);
    fn_802D7018(a, lbl_803515C4);
    fn_802D31EC(a, -30.0f);
    // dialog box and its text
    char* box = self + 0x3e88;
    fn_802D24E4(box, Tex(0x1a8), 0x12345678, 0, 1, 1);
    float bw = SW * 0.5f;
    fn_802D3130(box, bw, SH * 0.25f);
    fn_802D309C(box, 0.5f, 0.5f);
    fn_802D32EC(box, 0.0f, 0.0f, 0.0f, 1.0f);
    fn_802D3024(box, 0.5f, 0.52f);
    fn_802D31F4(box, 0x700d);
    fn_802D3E30(box);
    char* txt = self + 0x4024;
    fn_802D3024(txt, 0.5f, 0.52f);
    fn_802D309C(txt, 0.5f, 0.5f);
    fn_802D89C8(txt, 25.0f, -2.0f, 0.0f, fn_802D405C(box) * 0.9f, 25.0f);
    fn_802D3EAC(txt);
    fn_802D31F4(txt, 0x700e);
    fn_802D8B10(txt, SW * 0.46f);
    fn_802D8B20(txt, 0.5f);
    fn_802D3E30(txt);
}

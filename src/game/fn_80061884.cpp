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
extern GP(char) gWorld;
void fn_80061688(char*);
void fn_8006172C(char*);
void fn_80061500(char*);
void fn_80061614(char*);
float GetScreenWidthF(void);                 // screen width
float GetScreenHeightF(void);                 // screen height
void UiAnimator__ClearKeys(char*);                 // clear keys
void fn_802C6DA8(char*, float, float);
void fn_802D19DC(char*, int);
void fn_800612EC(char* self, Spr* icon, int id, float size, float x, float y, Spr* label,
                 float a, float b, float w, float c);
// non-virtual sprite/text calls (the original calls these directly)
void fn_802D24E4(char*, int tex, int id, int, int, int);   // init
void CMenuItem_SetSize(char*, float, float);   // anchor
void fn_802D3024(char*, float, float);   // position
void CMenuItem_SetPos(char*, float, float);   // position (pixels)
void fn_802D3010(char*, F32*, F32*);   // get position; out a2=1 a3=1
void fn_802D3198(char*, float);          // width
void fn_802D31A0(char*, float);          // height
void fn_802D3130(char*, float, float);   // size
void fn_802D30C8(char*, float, float);   // scale
void fn_802D30D4(char*);
void fn_802D31EC(char*, float);          // rotation
void fn_802D3284(char*, float);
void fn_802D31F4(char*, int);            // flags
void CMenuItem_SetColor(char*, float, float, float, float);
void fn_802D348C(char*, float);
void fn_802D3E30(char*);
void fn_802D3EAC(char*);
float fn_802D405C(char*);
void CTextItem_SetText(char*, const char*);    // text
void fn_802D89C8(char*, float, float, float, float, float);
void fn_802D8B10(char*, float);
void fn_802D8B20(char*, float);
}
#define W(off) ((Wd*)(s + (off)))
static inline char* Game() { return gWorld; }
static inline char* Res() { return F(GP(char), Game(), 0x388c); }
static inline int Tex(int off) { return F(S32, Res(), off); }
static inline void SetText(char* w, const char* t) { CTextItem_SetText(w, t); }
static inline void SetWrap(Wd* w, float v) { w->SetV3f8(v); }

// Menu screen setup: reset state (level index from the game, or -1 past 23), build the
// background, the four corner sprites (0x2940.., stride 0x19c), title, two rows of three
// icon+label entries, captions, arrows around the selected entry, and the dialog box.
extern "C" void fn_80061884(char* s)
{
    F(S32, s, 0x3e7c) = 0;
    F(F32, s, 0x3e84) = 0.0f;
    F(S32, s, 0x3e80) = 0;
    F(S32, s, 0x1a0) = F(S32, F(GP(char), gWorld, 0x3a0), 4);
    if (F(S32, s, 0x1a0) > 0x17) F(S32, s, 0x1a0) = -1;
    F(S32, s, 0x1a4) = 0;
    F(S32, s, 0x1ac) = 30;
    fn_80061688(s);
    fn_8006172C(s);
    fn_80061500(s);
    fn_80061614(s);
    F(S32, s, 0x1b4) = 0;
    int i;
    for (i = 0; i < 3; i++) F(S32, s, 0x1b8 + i * 4) = 0;
    F(S32, s, 0x1c4) = 0;
    float sw = GetScreenWidthF(), sh = GetScreenHeightF();
    W(0)->Init(Tex(0x19c), 0x12345678, 0, 1, 1);
    W(0)->SetPos(0.0f, 0.0f);
    W(0)->SetSize(sw, sh);
    W(0)->SetV100(0.0f, 0.0f, 0.0f, 0.4f);
    W(0)->SetV120(0.0f, 0.0f, 0.0f, 0.4f);
    W(0)->SetFlags(0x7000);
    W(0)->SetV1c0(0);
    UiAnimator__ClearKeys(F(GP(char), s, 0x164) + 0x304);
    UiAnimator__ClearKeys(F(GP(char), s, 0x164) + 0x334);
    UiAnimator__ClearKeys(F(GP(char), s, 0x164) + 0x364);
    UiAnimator__ClearKeys(F(GP(char), s, 0x164) + 0x394);
    fn_802C6DA8(F(GP(char), s, 0x164) + 0x304, 0.0f, 0.2f);
    fn_802C6DA8(F(GP(char), s, 0x164) + 0x334, 0.0f, 0.2f);
    fn_802C6DA8(F(GP(char), s, 0x164) + 0x364, 0.0f, 0.2f);
    fn_802C6DA8(F(GP(char), s, 0x164) + 0x394, 0.0f, 0.2f);
    fn_802C6DA8(F(GP(char), s, 0x164) + 0x304, 1.0f, 1.0f);
    fn_802C6DA8(F(GP(char), s, 0x164) + 0x334, 1.0f, 1.0f);
    fn_802C6DA8(F(GP(char), s, 0x164) + 0x364, 1.0f, 1.0f);
    fn_802C6DA8(F(GP(char), s, 0x164) + 0x394, 1.0f, 1.0f);
    fn_802D19DC(F(GP(char), s, 0x164), 0);
    // corner sprites
    W(0x2940)->Init(Tex(0x1a8), 4, 0, 1, 1);
    W(0x2940)->SetPos(0.0f, 0.0f);
    W(0x2adc)->Init(Tex(0x1a8), 4, 0, 1, 1);
    W(0x2adc)->SetPos(0.5f, 0.0f);
    W(0x2adc)->SetV160(1.0f, 0.0f, 0.0f, 1.0f);
    W(0x2c78)->Init(Tex(0x1a8), 4, 0, 1, 1);
    W(0x2c78)->SetPos(0.0f, 0.5f);
    W(0x2c78)->SetV160(0.0f, 1.0f, 1.0f, 0.0f);
    W(0x2e14)->Init(Tex(0x1a8), 4, 0, 1, 1);
    W(0x2e14)->SetPos(0.5f, 0.5f);
    W(0x2e14)->SetV160(1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        Wd* c = W(0x2940 + i * 0x19c);
        c->SetSize(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.5f);
        c->SetFlags(0x7001);
    }
    // title
    fn_802D24E4(s + 0x2fb0, Tex(0x1a8), 10, 0, 1, 1);
    CMenuItem_SetSize(s + 0x2fb0, 0.5f, 0.0f);
    fn_802D3024(s + 0x2fb0, 0.5f, 0.325f);
    fn_802D3198(s + 0x2fb0, GetScreenWidthF() * 0.6f);
    fn_802D31A0(s + 0x2fb0, GetScreenHeightF() * 0.5f);
    fn_802D31F4(s + 0x2fb0, 0x7001);
    // two rows of three entries
    float dx = 0.45454545f, y1 = 0.22f, size = 1.2f, fw = 50.0f, fh = -4.0f, off = 0.0f;
    fn_800612EC(s, (Spr*)(s + 0x8d8), 7, size, dx * 0.69f, y1, (Spr*)(s + 0xa74), fw, fh, off, 0.5f);
    fn_800612EC(s, (Spr*)(s + 0x550), 8, size, dx * 1.09f, y1, (Spr*)(s + 0x6ec), fw, fh, off, 0.5f);
    fn_800612EC(s, (Spr*)(s + 0x1c8), 9, size, dx * 1.49f, y1, (Spr*)(s + 0x364), fw, fh, off, 0.5f);
    float dx2 = 0.22222222f, y2 = 0.55f, size2 = 0.9f, fw2 = 45.0f, fh2 = -3.0f;
    fn_800612EC(s, (Spr*)(s + 0x1370), 7, size2, dx2 * 1.4f, y2, (Spr*)(s + 0x150c), fw2, fh2, off, 0.5f);
    fn_800612EC(s, (Spr*)(s + 0xfe8), 8, size2, dx2 * 2.25f, y2, (Spr*)(s + 0x1184), fw2, fh2, off, 0.5f);
    fn_800612EC(s, (Spr*)(s + 0xc60), 9, size2, dx2 * 3.1f, y2, (Spr*)(s + 0xdfc), fw2, fh2, off, 0.5f);
    // captions
    fn_802D3024(s + 0x16f8, 0.5f, y2 - 0.14f);
    fn_802D89C8(s + 0x16f8, 32.0f, -1.0f, 0.0f, 0.0f, 0.0f);
    CMenuItem_SetSize(s + 0x16f8, 0.5f, 0.5f);
    fn_802D3EAC(s + 0x16f8);
    fn_802D31F4(s + 0x16f8, 0x7006);
    fn_802D8B20(s + 0x16f8, 0.5f);
    SetWrap(W(0x16f8), GetScreenWidthF() * 0.54f);
    SetText(s + 0x16f8, "Snowboard Air Time - One and Two Player");
    float y3 = 0.7f;
    fn_802D3024(s + 0x18e4, 0.5f, y3);
    fn_802D89C8(s + 0x18e4, 25.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    CMenuItem_SetSize(s + 0x18e4, 0.5f, 0.5f);
    fn_802D3EAC(s + 0x18e4);
    fn_802D31F4(s + 0x18e4, 0x7008);
    fn_802D8B20(s + 0x18e4, 0.5f);
    SetWrap(W(0x18e4), GetScreenWidthF() * 0.54f);
    // left/right arrows with their labels
    float y4 = 0.84f;
    fn_802D24E4(s + 0x314c, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(s + 0x314c);
    CMenuItem_SetSize(s + 0x314c, 0.5f, 0.5f);
    fn_802D3024(s + 0x314c, 0.25f, y4);
    fn_802D31EC(s + 0x314c, -90.0f);
    fn_802D31F4(s + 0x314c, 0x7009);
    fn_802D24E4(s + 0x32e8, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(s + 0x32e8);
    CMenuItem_SetSize(s + 0x32e8, 0.5f, 0.5f);
    fn_802D3024(s + 0x32e8, 0.75f, y4);
    fn_802D31EC(s + 0x32e8, 90.0f);
    fn_802D31F4(s + 0x32e8, 0x7009);
    fn_802D3024(s + 0x1ad0, 0.29f, y4);
    fn_802D89C8(s + 0x1ad0, 25.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    CMenuItem_SetSize(s + 0x1ad0, 0.0f, 0.5f);
    fn_802D3EAC(s + 0x1ad0);
    fn_802D31F4(s + 0x1ad0, 0x700a);
    SetText(s + 0x1ad0, "Previous Card");
    fn_802D3024(s + 0x1cbc, 0.71f, y4);
    fn_802D89C8(s + 0x1cbc, 25.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    CMenuItem_SetSize(s + 0x1cbc, 1.0f, 0.5f);
    fn_802D3EAC(s + 0x1cbc);
    fn_802D31F4(s + 0x1cbc, 0x700a);
    SetText(s + 0x1cbc, "Next Card");
    // button hints: icon and label, three times
    float one = 1.0f, edge = 0.1f, gap = 0.04f, y5 = 0.9f, mid = 0.43f;
    fn_802D24E4(s + 0x1ea8, Tex(0x19c), 23, 0, 1, 1);
    fn_802D30D4(s + 0x1ea8);
    CMenuItem_SetSize(s + 0x1ea8, 0.5f, 0.5f);
    fn_802D3024(s + 0x1ea8, edge, y5);
    fn_802D31F4(s + 0x1ea8, 0x700b);
    fn_802D3024(s + 0x2044, edge + gap, y5);
    fn_802D89C8(s + 0x2044, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    CMenuItem_SetSize(s + 0x2044, 0.0f, 0.5f);
    fn_802D3EAC(s + 0x2044);
    fn_802D31F4(s + 0x2044, 0x700b);
    SetText(s + 0x2044, "Mix");
    fn_802D24E4(s + 0x2230, Tex(0x19c), 22, 0, 1, 1);
    fn_802D30D4(s + 0x2230);
    CMenuItem_SetSize(s + 0x2230, 0.5f, 0.5f);
    fn_802D3024(s + 0x2230, one - edge, y5);
    fn_802D31F4(s + 0x2230, 0x700b);
    fn_802D3024(s + 0x23cc, one - edge - gap, y5);
    fn_802D89C8(s + 0x23cc, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    CMenuItem_SetSize(s + 0x23cc, one, 0.5f);
    fn_802D3EAC(s + 0x23cc);
    fn_802D31F4(s + 0x23cc, 0x700b);
    SetText(s + 0x23cc, "Back");
    fn_802D24E4(s + 0x25b8, Tex(0x19c), 25, 0, 1, 1);
    fn_802D30D4(s + 0x25b8);
    CMenuItem_SetSize(s + 0x25b8, 0.5f, 0.5f);
    fn_802D3024(s + 0x25b8, mid, y5);
    fn_802D31F4(s + 0x25b8, 0x700b);
    fn_802D3024(s + 0x2754, mid + gap, y5);
    fn_802D89C8(s + 0x2754, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    CMenuItem_SetSize(s + 0x2754, 0.0f, 0.5f);
    fn_802D3EAC(s + 0x2754);
    fn_802D31F4(s + 0x2754, 0x700b);
    SetText(s + 0x2754, "Help");
    // four arrows around entry 0xc60 (70 pixels away)
    float x, y;
    fn_802D24E4(s + 0x3620, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(s + 0x3620);
    CMenuItem_SetSize(s + 0x3620, 0.5f, 0.5f);
    fn_802D30C8(s + 0x3620, 0.7f, 0.7f);
    fn_802D31F4(s + 0x3620, 0x700b);
    fn_802D3010(s + 0xc60, &x, &y);   // out a2=1 a3=1
    CMenuItem_SetPos(s + 0x3620, x, y - 70.0f);
    fn_802D24E4(s + 0x37bc, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(s + 0x37bc);
    fn_802D3284(s + 0x37bc, 180.0f);
    CMenuItem_SetSize(s + 0x37bc, 0.5f, 0.5f);
    fn_802D30C8(s + 0x37bc, 0.7f, 0.7f);
    fn_802D31F4(s + 0x37bc, 0x700b);
    fn_802D3010(s + 0xc60, &x, &y);   // out a2=1 a3=1
    CMenuItem_SetPos(s + 0x37bc, x, y + 70.0f);
    fn_802D31EC(s + 0x37bc, 180.0f);
    fn_802D24E4(s + 0x3958, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(s + 0x3958);
    fn_802D3284(s + 0x3958, -90.0f);
    CMenuItem_SetSize(s + 0x3958, 0.5f, 0.5f);
    fn_802D30C8(s + 0x3958, 0.7f, 0.7f);
    fn_802D31F4(s + 0x3958, 0x700b);
    fn_802D3010(s + 0xc60, &x, &y);   // out a2=1 a3=1
    CMenuItem_SetPos(s + 0x3958, x - 70.0f, y);
    fn_802D31EC(s + 0x3958, 270.0f);
    fn_802D24E4(s + 0x3af4, Tex(0x1a8), 5, 0, 1, 1);
    fn_802D30D4(s + 0x3af4);
    fn_802D3284(s + 0x3af4, 90.0f);
    CMenuItem_SetSize(s + 0x3af4, 0.5f, 0.5f);
    fn_802D30C8(s + 0x3af4, 0.7f, 0.7f);
    fn_802D31F4(s + 0x3af4, 0x700b);
    fn_802D3010(s + 0xc60, &x, &y);   // out a2=1 a3=1
    CMenuItem_SetPos(s + 0x3af4, x + 70.0f, y);
    fn_802D31EC(s + 0x3af4, 90.0f);
    // tilted banner
    fn_802D3024(s + 0x3c90, 0.5f, 0.55f);
    fn_802D89C8(s + 0x3c90, 140.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    CMenuItem_SetSize(s + 0x3c90, 0.5f, 0.5f);
    fn_802D31F4(s + 0x3c90, 0x7004);
    fn_802D348C(s + 0x3c90, 0.5f);
    SetText(s + 0x3c90, "Mixed");
    fn_802D31EC(s + 0x3c90, -30.0f);
    // dialog box and its text
    fn_802D24E4(s + 0x3e88, Tex(0x1a8), 0x12345678, 0, 1, 1);
    float bw = GetScreenWidthF() * 0.5f;
    fn_802D3130(s + 0x3e88, bw, GetScreenHeightF() * 0.25f);
    CMenuItem_SetSize(s + 0x3e88, 0.5f, 0.5f);
    CMenuItem_SetColor(s + 0x3e88, 0.0f, 0.0f, 0.0f, one);
    fn_802D3024(s + 0x3e88, 0.5f, 0.52f);
    fn_802D31F4(s + 0x3e88, 0x700d);
    fn_802D3E30(s + 0x3e88);
    fn_802D3024(s + 0x4024, 0.5f, 0.52f);
    CMenuItem_SetSize(s + 0x4024, 0.5f, 0.5f);
    fn_802D89C8(s + 0x4024, 25.0f, -2.0f, 0.0f, fn_802D405C(s + 0x3e88) * 0.9f, 25.0f);
    fn_802D3EAC(s + 0x4024);
    fn_802D31F4(s + 0x4024, 0x700e);
    fn_802D8B10(s + 0x4024, GetScreenWidthF() * 0.46f);
    fn_802D8B20(s + 0x4024, 0.5f);
    fn_802D3E30(s + 0x4024);
}

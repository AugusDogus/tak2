#include "port/types.h"
struct TxtBase {
    char data[0x198];   // vtable pointer at +0x198
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18();
    virtual void SetPos(float x, float y);   // vtable +0xa0
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61();
    virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67();
    virtual void s68(); virtual void s69(); virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73();
    virtual void s74(); virtual void s75(); virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79();
    virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83(); virtual void s84(); virtual void s85();
    virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89(); virtual void s90(); virtual void s91();
    virtual void s92(); virtual void s93(); virtual void s94(); virtual void s95(); virtual void s96(); virtual void s97();
    virtual void s98(); virtual void s99(); virtual void s100(); virtual void s101(); virtual void s102(); virtual void s103();
    virtual void s104(); virtual void s105(); virtual void s106(); virtual void s107(); virtual void s108(); virtual void s109();
    virtual void s110(); virtual void s111(); virtual void s112(); virtual void s113(); virtual void s114(); virtual void s115();
    virtual void s116(); virtual void s117();
    virtual void SetScale1(float);   // vtable +0x3b8
    virtual void s119(); virtual void s120(); virtual void s121(); virtual void s122(); virtual void s123(); virtual void s124();
    virtual void s125(); virtual void s126(); virtual void s127(); virtual void s128(); virtual void s129(); virtual void s130();
    virtual void s131();
    virtual void SetAlpha(float);   // vtable +0x428
};
struct Txt : public TxtBase {
    char p19c[0x1ec - 0x19c];
};
struct Frame { S32 x0; char sprite[0x670]; };
struct ScrBase {
    char data[0x198];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65();
    virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69(); virtual void s70(); virtual void s71();
    virtual void s72(); virtual void s73(); virtual void s74(); virtual void s75(); virtual void s76(); virtual void s77();
    virtual void s78(); virtual void s79(); virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83();
    virtual void s84(); virtual void s85(); virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89();
    virtual void s90(); virtual void s91(); virtual void s92(); virtual void s93(); virtual void s94(); virtual void s95();
    virtual void s96(); virtual void s97(); virtual void s98(); virtual void s99(); virtual void s100(); virtual void s101();
    virtual void s102(); virtual void s103();
    virtual void V348(int);   // vtable +0x348
    virtual void s105();
    virtual void V358(int);   // vtable +0x358
    virtual void s107();
    virtual void V368(int);   // vtable +0x368
};
struct Scr : public ScrBase {
    char p19c[0x41d8 - 0x19c];
    Txt title;                               // +0x41d8
    Txt left1;                               // +0x43c4
    Txt left2;                               // +0x45b0
    char db[0x4c40 - 0x479c];                // +0x479c
    Txt cutscene;                            // +0x4c40
    Txt right;                               // +0x4e2c
    Txt lines[6];                            // +0x5018
    char p5ba0[0x6b00 - 0x5ba0];
    S32 x6b00;
    char p6b04[0x810c - 0x6b04];
    S32 ready;                               // +0x810c
    Frame frames[4];                         // +0x8110
};
extern "C" {
int fn_802CA594(void*, const char*);
void fn_802CA66C(void*);
void CMenuItem_AddChild(void*, void*);
void fn_802D8A88(void*, float);
void CMenuItem_SetPos(void*, float, float);
void CTextItem_SetText(void*, const char*);
void fn_802D3E30(void*);
void fn_80058ED0(void*, void*, float, float, float, float, float, float, float);
void fn_8005A1B4(void*, int);
void fn_8005A1E0(void*, int);
void fn_8005A20C(void*, int);
void fn_8005A238(void*, int);
}

// Build the screen: title and labels, a column of six text lines, and the four sprite frames.
extern "C" void fn_80059174(Scr* s)
{
    fn_802CA594(s->db, "shell\\shell.dbl");
    fn_802CA66C(s->db);
    CMenuItem_AddChild(s, &s->title);
    CMenuItem_AddChild(s, &s->right);
    CMenuItem_AddChild(s, &s->left1);
    CMenuItem_AddChild(s, &s->left2);
    fn_802D8A88(&s->title, 24.0f);
    CMenuItem_SetPos(&s->title, 500.0f, 20.0f);
    fn_802D8A88(&s->left1, 24.0f);
    CMenuItem_SetPos(&s->left1, 10.0f, 20.0f);
    fn_802D8A88(&s->left2, 24.0f);
    CMenuItem_SetPos(&s->left2, 10.0f, 44.0f);
    fn_802D8A88(&s->right, 24.0f);
    CMenuItem_SetPos(&s->right, 360.0f, 20.0f);
    CMenuItem_AddChild(s, &s->cutscene);
    CTextItem_SetText(&s->cutscene, "Placeholder cut scene");
    fn_802D8A88(&s->cutscene, 60.0f);
    CMenuItem_SetPos(&s->cutscene, 80.0f, 350.0f);
    fn_802D3E30(&s->cutscene);
    for (int i = 0; i < 6; i++) {
        CMenuItem_AddChild(s, &s->lines[i]);
        s->lines[i].SetScale1(20.0f);
        s->lines[i].SetPos(8.0f, (float)i * 24.0f + 352.0f);
        s->lines[i].SetAlpha(20.0f);
    }
    s->x6b00 = 0;
    s->frames[0].x0 = 0;
    s->frames[1].x0 = 0;
    s->frames[2].x0 = 0;
    s->frames[3].x0 = 0;
    fn_80058ED0(s, s->frames[0].sprite, 20.0f, 615.0f, 40.0f, 450.00003f,
                1.0f, 0.0f, 0.0f);
    fn_80058ED0(s, s->frames[1].sprite, 20.0f, 620.0f, 20.0f, 460.0f,
                0.0f, 1.0f, 1.0f);
    fn_80058ED0(s, s->frames[2].sprite, 25.599995f, 614.4f, 35.999992f, 444.0f,
                1.0f, 1.0f, 1.0f);
    fn_80058ED0(s, s->frames[3].sprite, 32.000008f, 608.0f, 24.000006f, 456.0f,
                0.0f, 1.0f, 0.0f);
    fn_8005A1B4(s, 0);
    fn_8005A1E0(s, 0);
    fn_8005A20C(s, 0);
    fn_8005A238(s, 0);
    s->V348(0);
    s->V358(0);
    s->V368(0);
    s->ready = 1;
}

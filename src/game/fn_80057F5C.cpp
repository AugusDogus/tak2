#include "port/types.h"
struct Text {
    char data[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void Draw();   // vtable +0x38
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
    virtual void SetPos(float, float);   // vtable +0xa0
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void SetScale(float, float);   // vtable +0xc0
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void SetAlign(float, float);   // vtable +0xe0
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void SetColor(int, int, int, int);   // vtable +0x108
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
    virtual void SetText(const char*);   // vtable +0x338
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
    virtual float Height();   // vtable +0x3c0
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void SetSpacing(float);   // vtable +0x3e8
};
struct Banner { S32 on; F32 showAt; F32 scrollAt; F32 y; F32 height; GP(Text) text; };
struct Clock { char p[0x24]; F32 now; };
extern "C" {
extern Clock lbl_803D525C;              // frame timer
extern F32 lbl_803D5280[];            // game time
extern char lbl_803500E8[];             // banner text
extern float lbl_80350340[], lbl_80350344[], lbl_80350348[], lbl_8035034C[];
extern const float lbl_80350350[], lbl_80350354[];
extern float lbl_80350358[], lbl_8035035C[], lbl_80350360[], lbl_80350364[];
void* fn_801BB8D8(unsigned int);        // operator new
Text* fn_802D6D08(void*);               // text ctor
float fn_802D2388(void);                // screen width
float fn_802D23D4(void);                // screen height
void fn_8005812C(Banner*);
}

// Show the scrolling banner text: create it if needed, lay it out at the bottom, schedule
// the scroll.
extern "C" void fn_80057F5C(Banner* b) {
    if (!b->text) b->text = fn_802D6D08(fn_801BB8D8(0x1ec));
    b->y = lbl_80350340[0];
    b->text->SetColor(0xff, 0xff, 0xff, 0xff);
    b->text->SetScale(lbl_80350344[0], lbl_80350344[0]);
    b->text->SetAlign(lbl_80350348[0], lbl_8035034C[0]);
    b->text->SetPos(fn_802D2388() * lbl_80350348[0], fn_802D23D4() - b->y);
    b->text->SetSpacing(lbl_8035034C[0]);
    b->text->SetText(lbl_803500E8);
    b->text->Draw();
    b->height = b->text->Height();
    b->showAt = lbl_803D525C.now + lbl_80350350[0];
    b->scrollAt = lbl_803D525C.now + lbl_80350354[0];
    b->on = 1;
}

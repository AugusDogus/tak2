#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pair { S32 a, b; };
struct Wd {
    char data[0x198];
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
    virtual void Fail(int);   // vtable +0x378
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
    virtual void Message(Pair);   // vtable +0x3d0
};
struct Card {
    char data[0xc];
    virtual void s0();
    virtual int Check(int);   // vtable +0x10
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
    virtual void Free(int, U32*, U32*);   // vtable +0xc8
};
struct Busy { S32 a, b, flag; };
struct Panel { char pad[0x60]; S32 slot[3]; };
extern "C" {
extern GP(Busy) gEngine;
extern GP(Card) gGfx;
extern GP(char) gGame;              // HUD
extern char lbl_8034DD48[];
extern Pair lbl_8034DDBC[];             // message id
void fn_801BC184(float);                // wait
void UiAnimator__ClearKeys(void*);                // clear keys
void fn_802C6DA8(void*, float, float);  // add key
void fn_802C720C(void*, int);
void fn_802C71CC(void*, int);
void UiAnimator__Restart(void*, int);
void CTextItem_SetText(void*, const char*);   // set text
int SaveGame__ScanStorageSlots(void*);                 // read the save slots
int fn_8007487C(void*, int);            // blocks per save
}

// Boot-time memory card check: play the intro fade, then make sure the card has room for a save.
extern "C" void fn_80048F9C(Wd* w) {
    unsigned int files, bytes;
    gEngine->flag = 1;
    fn_801BC184(0.2f);
    UiAnimator__ClearKeys(F(char*, w, 0x46968) + 0xf4);
    fn_802C6DA8(F(char*, w, 0x46968) + 0xf4, 0.0f, 1.1f);
    fn_802C6DA8(F(char*, w, 0x46968) + 0xf4, 0.5f, 1.0f);
    fn_802C720C(F(char*, w, 0x46968) + 0xf4, 1);
    UiAnimator__Restart(F(char*, w, 0x46968) + 0xf4, 0);
    UiAnimator__ClearKeys(F(char*, w, 0x46968) + 0x124);
    fn_802C6DA8(F(char*, w, 0x46968) + 0x124, 0.0f, 1.1f);
    fn_802C6DA8(F(char*, w, 0x46968) + 0x124, 0.5f, 1.0f);
    fn_802C720C(F(char*, w, 0x46968) + 0x124, 1);
    UiAnimator__Restart(F(char*, w, 0x46968) + 0x124, 0);
    UiAnimator__ClearKeys(F(char*, w, 0x46968) + 0x244);
    fn_802C6DA8(F(char*, w, 0x46968) + 0x244, 0.0f, 0.0f);
    fn_802C6DA8(F(char*, w, 0x46968) + 0x244, 0.5f, 1.0f);
    fn_802C71CC(F(char*, w, 0x46968) + 0x244, 1);
    UiAnimator__Restart(F(char*, w, 0x46968) + 0x244, 0);
    CTextItem_SetText((char*)w + 0x46804, lbl_8034DD48);
    fn_801BC184(2.0f);
    UiAnimator__ClearKeys(F(char*, w, 0x46968) + 0x244);
    fn_802C6DA8(F(char*, w, 0x46968) + 0x244, 0.0f, 1.0f);
    fn_802C6DA8(F(char*, w, 0x46968) + 0x244, 0.15f, 0.0f);
    fn_802C71CC(F(char*, w, 0x46968) + 0x244, 1);
    UiAnimator__Restart(F(char*, w, 0x46968) + 0x244, 0);
    fn_801BC184(0.25f);
    int r = gGfx->Check(0);
    Busy* b = gEngine;
    b->flag = 0;
    if (r) {
        w->Fail(r);
        return;
    }
    char* h = gGame;
    F(int, h, 0xe0) = 1;
    b->flag = 1;
    r = SaveGame__ScanStorageSlots(F(void*, h, 0x54a4));
    if (r != 0 && r != 2) {
        w->Fail(r);
        return;
    }
    gGfx->Check(0);
    int used = 0;
    for (int i = 0; i < 3; i++) {
        if (F(Panel*, gGame, 0x54a4)->slot[i]) used++;
    }
    if (used == 3) used = 1;
    unsigned int need = used * fn_8007487C(F(void*, gGame, 0x54a4), 0);
    gGfx->Free(0, &files, &bytes);
    if (files < (unsigned int)used || bytes < need) {
        w->Fail(4);
        return;
    }
    w->Message(lbl_8034DDBC[0]);
}

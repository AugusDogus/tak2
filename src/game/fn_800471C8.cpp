#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923054a4=0x92310000,0x80404F64=0x92400000,0x92403888=1 PPC_RET=fn_802CF1CC=0x210,fn_80071CEC=1
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923054a4=0x92310000,0x80404F64=0x92400000,0x92403888=1 PPC_RET=fn_802CF1CC=0x211,fn_80071CEC=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923054a4=0x92310000,0x80404F64=0x92400000,0x92403888=0 PPC_RET=fn_802CF1CC=0x212,fn_80071CEC=0
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923054a4=0x92310000,0x80404F64=0x92400000,0x92403888=0 PPC_RET=fn_802CF1CC=0x213,fn_80071CEC=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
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
    virtual void s110();
    virtual void s111();
    virtual void Ask(const char*, const char*, const char*, const char*, int, int, void (*)(void), int, int);   // vtable +0x388
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void Message(Pair*);   // vtable +0x3d0
};
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
extern GP(char) lbl_80404F64;              // game globals
extern char lbl_8034D90C[];             // slot text format
extern char lbl_8034D91C[];
extern char lbl_8034D118[];             // "Yes"
extern char lbl_8034D11C[];             // "No"
extern char lbl_8034CE68[];             // sound
extern Pair lbl_8034D954[];             // message id
extern const F32 lbl_8034D95C[];
extern const F32 lbl_8034D960[];
extern const F32 lbl_8034D964[];
int fn_802CF198(void*);
int fn_802CF1CC(void*);                 // selected button
int fn_800747B0(void*);
void fn_802CDD90(void*, float, int);
void fn_800743A4(void*, int);
int fn_80071CEC(void*);
void fn_800680E4(void*, int, int);
const char* fn_802D6284(const char*, ...);   // format into a static buffer
void fn_8005CBE4(void);
int fn_801C09A4(const char*, int, float, float);   // play sound
void fn_801BC1C4(void);                 // end task
}

static inline Wd* Menu() { return F(Wd*, lbl_80404F64, 0x388c); }

// File list result: select the chosen slot and load it; in game, start the level or ask again.
extern "C" void fn_800471C8(Wd* w) {
    char* dlg = (char*)w + 0x220f8;
    fn_802CF198(dlg);
    fn_800747B0(F(void*, lbl_80404EDC, 0x54a4));
    if (F(int, lbl_80404F64, 0x3888)) fn_802CDD90((char*)w + 0x17400, lbl_8034D95C[0], 0);
    switch (fn_802CF1CC(dlg)) {
    case 0x210: F(int, F(char*, lbl_80404EDC, 0x54a4), 0x48) = 0; break;
    case 0x211: F(int, F(char*, lbl_80404EDC, 0x54a4), 0x48) = 1; break;
    case 0x212: F(int, F(char*, lbl_80404EDC, 0x54a4), 0x48) = 2; break;
    }
    char* hud = lbl_80404EDC;
    F(int, F(char*, hud, 0x54a4), 0x5c) = 1;
    char* save = F(char*, hud, 0x54a4);
    fn_800743A4(save, F(int, save, 0x48));
    if (fn_80071CEC(F(void*, lbl_80404EDC, 0x54a4))) {
        if (F(int, lbl_80404F64, 0x3888)) fn_800680E4(lbl_80404F64, -1, 0);
    } else if (F(int, lbl_80404F64, 0x3888)) {
        Menu()->Ask(fn_802D6284(lbl_8034D90C, F(int, F(char*, lbl_80404EDC, 0x54a4), 0x48) + 1),
               lbl_8034D91C, lbl_8034D118, lbl_8034D11C, 0x128, 0x129, fn_8005CBE4, 0, 1);
    } else {
        fn_801C09A4(lbl_8034CE68, 0, lbl_8034D960[0], lbl_8034D964[0]);
        fn_802CDD90((char*)w + 0x17400, lbl_8034D95C[0], 0);
        Pair m = lbl_8034D954[0];
        w->Message(&m);
    }
    fn_801BC1C4();
}

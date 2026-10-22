#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct Scr {
    char data[0x198];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34();
    virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44();
    virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54();
    virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64();
    virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69();
    virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73(); virtual void s74();
    virtual void s75(); virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79();
    virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83(); virtual void s84();
    virtual void s85(); virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89();
    virtual void s90(); virtual void s91(); virtual void s92(); virtual void s93(); virtual void s94();
    virtual void s95(); virtual void s96(); virtual void s97(); virtual void s98(); virtual void s99();
    virtual void s100(); virtual void s101(); virtual void s102(); virtual void s103(); virtual void s104();
    virtual void s105(); virtual void s106(); virtual void s107(); virtual void s108(); virtual void s109();
    virtual void s110(); virtual void s111(); virtual void s112(); virtual void s113(); virtual void s114();
    virtual void s115(); virtual void s116(); virtual void s117(); virtual void s118(); virtual void s119();
    virtual void s120(); virtual void s121();
    virtual void Close(int);   // +0x3d8
};
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern S32 lbl_80404E08;
extern F32 lbl_803D5278[];          // frame time
extern const F32 lbl_8035060C[];
extern char lbl_80350600[], lbl_8034BB90[];
int fn_80054E80(void*, const char*, const char*, int);
void fn_8004FADC(char*, int, int, int, int);
void fn_8004FD88(char*, int, int, int, int, int);
}
static inline int Level() { return F(int, F(char*, lbl_80404F64, 0x3a0), 4); }
static inline void Award(char* pl) {
    int a = F(int, pl, 0x60fc);
    int f = fn_80054E80(lbl_80404EDC + 0x15c, lbl_80350600, lbl_8034BB90, Level());
    fn_8004FADC(pl, a, 0x14, f, 1);
}

// Results-screen timer: while it runs, keep the screen up; when it expires, close the screen
// once and put the player into the matching end-of-level pose.
extern "C" void fn_8005A264(Scr* s)
{
    char* g = lbl_80404F64;
    char* pl = ((Globals*)g)->Get(0);
    float t = F(float, s, 0x27064) - lbl_803D5278[0];
    F(float, s, 0x27064) = t;
    if (!(t >= lbl_8035060C[0])) {
        F(int, s, 0x6cf14) = 0;
        F(int, s, 0x6cf18) = 1;
        int lv = F(int, F(char*, g, 0x3a0), 4);
        if (lv == 0xf || lv == 0x11 || lv == 0x14)
            Award(pl);
        return;
    }
    if (F(int, s, 0x6cf14)) return;
    s->Close(0);
    if (F(int, pl, 0x6374) == 1) {
        fn_8004FD88(pl, F(int, pl, 0x60fc), 3, 0, 0, 0);
    } else {
        int lv = Level();
        if (lv == 0x30 || lv == 0xd || lv == 0xe || lv == 0x10 || lv == 0xf || lv == 0x12 ||
            lv == 0x11 || lv == 0x13 || lv == 0x14 || lv == 0x15 || lv == 0x16 ||
            (lv == 0x17 && !lbl_80404E08))
            fn_8004FD88(pl, F(int, pl, 0x60fc), 1, 0, 0, 1);
        else
            fn_8004FD88(pl, F(int, pl, 0x60fc), 2, 0, 0, 1);
    }
    int lv = Level();
    if (lv == 0xf || lv == 0x11 || lv == 0x14)
        Award(pl);
    F(int, s, 0x6cf14) = 1;
}

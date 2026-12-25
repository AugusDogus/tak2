#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802CF198=0x102 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x102 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x103 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x103 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x104 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x104 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x105 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x105 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x106 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x106 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x80000001 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x80000001 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x999
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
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
    virtual void Close(float, int);   // vtable +0x348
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
    virtual void Resume();   // vtable +0x3b0
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual void s162();
    virtual void s163();
    virtual void s164();
    virtual void s165();
    virtual void VolumeChanged();   // vtable +0x538
};
struct Page {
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
    virtual void SetFrame(int, int, int, int);   // vtable +0x68
};
struct Task {
    char data[0x8];
    virtual void s0();
    virtual void Run();   // vtable +0x10
};
struct Pad { char data[0xe4]; S32 rumbling; };
struct Pads {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual int Connected(int);   // vtable +0x38
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual struct Pad* Get(int);   // vtable +0x58
};
struct Opts { char pad[0x28]; F32 music; F32 sfx; S32 stereo; };
struct Level { S32 a; S32 id; char pad[0x18]; S32 mode; };
struct LevelInfo { char pad[0x20]; S32 flags; char pad2[0x10]; };
struct Hud { char pad[0xac]; S32 xac; char pad2[0x114 - 0xb0]; Opts opts; S32 fl[2]; };
struct Opt : Wd {
    char pad[0x15aec - 0x19c];
    Page a[2];
    Page b[2];
    char pad2[0x1a1bc - 0x1615c];
    S32 stereo;
    S32 fl[2];
    S32 savedFl[2];
    F32 savedMusic, savedSfx;
    F32 music, sfx;
};
extern "C" {
extern GP(char) lbl_80405788;              // sound system
extern GP(Hud) lbl_80404EDC;               // HUD
extern GP(char) lbl_80404F64;              // game globals
extern GP(Pads) lbl_804055C4;
extern LevelInfo lbl_80399440[];        // level table
int fn_802CF198(void*);                 // focused button
int fn_8025BCDC(void*, int);
void fn_802D2FB0(void*, int, int, int, int);   // set page frame
float fn_8025BB94(void*);
float fn_8025BC04(void*);
void fn_8025B5C0(void*, int);
void fn_8025B510(void*, int);
void fn_802605D0(void*, float);
}

// Two players on a split-screen level or in mode 5 (same test as fn_8004C3E0).
static inline int NumPlayers() {
    Level* lv = F(Level*, lbl_80404F64, 0x3a0);
    int n;
    if (((lbl_80399440[lv->id].flags & 0x80) && F(int, lbl_80404EDC, 0xf0)) || lv->mode == 5) n = 2;
    else n = 1;
    return n;
}

// Options screen "select": reset to defaults, or leave (keeping the settings) on back.
extern "C" void fn_8004C5EC(Opt* w) {
    switch (fn_802CF198((char*)w + 0xab0c)) {
    case 0x102:
    case 0x103:
    case 0x104:
    case 0x105:
        break;
    case 0x106: {
        w->sfx = w->music = 0.7f;
        w->stereo = 1;
        fn_8025BCDC(lbl_80405788, 1);
        fn_802D2FB0((char*)w + 0x157b4, 0x26, 0, 1, 1);
        fn_802D2FB0((char*)w + 0x15950, 0x29, 0, 1, 1);
        int n = NumPlayers();   // unused: both players are reset
        for (int i = 0; i < 2; i++) {
            w->fl[i] = 1;
            w->a[i].SetFrame(0x21, 0, 1, 1);
            w->b[i].SetFrame(0x1f, 0, 1, 1);
        }
        w->VolumeChanged();
        break;
    }
    case 0x80000001: {
        w->Close(0.2f, 0);
        Opts* o = &lbl_80404EDC->opts;
        o->stereo = w->stereo;
        o->music = fn_8025BB94(lbl_80405788);
        Opts* o2 = &lbl_80404EDC->opts;
        o2->sfx = fn_8025BC04(lbl_80405788);
        for (int i = 0; i < 2; i++) {
            if (lbl_804055C4->Connected(i)) {
                lbl_804055C4->Get(i)->rumbling = w->fl[i];
                lbl_80404EDC->fl[i] = w->fl[i];
            }
        }
        if (F(int, lbl_80404EDC, 0xec)) {
            lbl_80404EDC->xac = 0;
            fn_8025B5C0(lbl_80405788, 1);
            F(Task*, lbl_80404F64, 0x3878)->Run();
        } else {
            fn_8025B510(lbl_80405788, 0);
            fn_802605D0(lbl_80405788, F(float, lbl_80404EDC, 0x140) * 0.25f);
            F(Wd*, lbl_80404F64, 0x388c)->Resume();
        }
        break;
    }
    default:
        break;
    }
}

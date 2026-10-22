#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// HUD node (vptr +0xc): +0x18 first attach to an empty list, +0x20 start.
struct HudNode {
    char data[0xc];
    virtual void s0();
    virtual void s1();
    virtual void Init();                   // +0x18
    virtual void Start();                  // +0x20
};
struct Wd {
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
    virtual void s120(); virtual void s121(); virtual void s122(); virtual void s123(); virtual void s124();
    virtual void s125();
    virtual void V3f8();                   // +0x3f8
};
extern "C" {
extern GP(char) lbl_8040572C;               // player records (0xe0 each; camera at +0x70, HUD list +0x80)
extern GP(char) lbl_804056A0;
extern GP(char) lbl_80405780;
extern char lbl_803A9380[];
extern char lbl_803D61C4[];
extern char lbl_80351E34[], lbl_80351E3C[], lbl_80351E48[], lbl_80351E54[], lbl_8034B93C[],
    lbl_80351D04[], lbl_80351CFC[];
extern char lbl_8036B148[], lbl_8036E7C8[], lbl_8036E788[], lbl_8036E768[], lbl_8036E7A8[],
    lbl_8036E7E8[], lbl_8036E808[];   // camera behaviour vtables
int fn_801C1D78(void*, char*);
int fn_801C2AE0(void*, char*, char*, F32*, int, int, int, int, float);
int fn_801C21FC(void*, char*);
void fn_802B3F2C(float);
void fn_80100168(char*, char*);
void fn_80101320(char*, char*, float, float, float);
void fn_800FC350(char*);
void fn_800FF80C(char*);
void fn_80102178(char*, char*);
void fn_80106D1C(char*, int, float);
int fn_80106BA0(char*, int, char*, float, float);
int fn_801CE3A8(void*, const char*, int);
Wd* fn_8005F8AC(void);
int fn_80214620(char*, int);             // camera mode switch
void fn_8010F108(char*, int);
void fn_801CD4A8(char*, char*, const char*);
void fn_801CD4EC(char*, int, char*);
void fn_802808FC(char*, int, const char*);
void fn_802809E4(char*, int, char*);
}
// link node n into player i's HUD list (circular; the first node is initialised), then start it
static inline void Attach(int i, char* n)
{
    char* pl = lbl_8040572C + i * 0xe0;
    char* h = F(char*, pl, 0x80);
    if (h) {
        char* nx = F(char*, h, 0);
        F(char*, h, 0) = n;
        F(char*, n, 4) = h;
        F(char*, n, 0) = nx;
        if (nx) {
            F(char*, nx, 4) = n;
        } else {
            F(char*, n, 0) = h;
            F(char*, h, 4) = n;
        }
    } else {
        F(char*, pl, 0x80) = n;
        ((HudNode*)n)->Init();
    }
    ((HudNode*)n)->Start();
}
static inline char* Behaviour(int size, char* vt)
{
    char* o = (char*)operator new(size);
    F(float, o, 0) = 0.0f;
    F(GP(char)*, o, 4) = (GP(char)*)vt;
    return o;
}

// HUD setup for every player: HUD scale (x0.8 with two players), the per-player node arrays
// (attached to the player's HUD list, ids and constants set), the camera behaviours for the
// level, camera mode (copying the camera state on a switch), then the player registration.
extern "C" int fn_80068B68(char* self)
{
    F(float, self, 0x1c08) = F(float, lbl_803A9380, 0x18);
    F(float, self, 0x1c0c) = F(float, lbl_803A9380, 0x18);
    fn_801C1D78(lbl_804056A0, lbl_80351E34);
    fn_801C2AE0(lbl_804056A0, lbl_80351E34, lbl_80351E3C, (F32*)(self + 0x1c08), 0, 0, -1, 0, 1.0f);
    fn_801C21FC(lbl_804056A0, lbl_80351E34);
    if (F(int, F(char*, self, 0x3a0), 0x10) == 2) F(float, self, 0x1c08) *= 0.8f;
    fn_802B3F2C(F(float, self, 0x1c08));
    fn_801C1D78(lbl_804056A0, lbl_80351E34);
    GP(char)* players = (GP(char)*)(self + 0x3dc);
    for (unsigned i = 0; i < F(unsigned, F(char*, self, 0x3a0), 0x10); i++) {
        char* n1 = self + 0x2718 + i * 0x198;
        char* n2 = self + 0x2a48 + i * 0x3c;
        char* n3 = self + 0x25f0 + i * 0x5c;
        char* n4 = self + 0x1dd0 + i * 0x410;
        char* n5 = self + 0x26a8 + i * 0x38;
        char* n6 = self + 0x2ac0 + i * 0x24;
        char* n7 = self + 0x2b08 + i * 0x44;
        char* n8 = self + 0x2c50 + i * 0x44;
        char* n9 = self + 0x2cd8 + i * 0x20;
        char* n10 = self + 0x2b90 + i * 0x60;
        char* n11 = self + 0x2d18 + i * 0x260;
        char* n12 = self + 0x31d8 + i * 0x44;
        char* n13 = self + 0x3260 + i * 0x38;
        char* n14 = self + 0x32d0 + i * 0x12c;
        char* n15 = self + 0x3528 + i * 0x6c;
        char* n16 = self + 0x3600 + i * 0xb4;
        char* n17 = self + 0x3768 + i * 0x58;
        Attach(i, n1); Attach(i, n2); Attach(i, n3); Attach(i, n4); Attach(i, n5); Attach(i, n6);
        Attach(i, n7); Attach(i, n8); Attach(i, n9); Attach(i, n10); Attach(i, n11); Attach(i, n12);
        Attach(i, n13); Attach(i, n14); Attach(i, n15); Attach(i, n16); Attach(i, n17);
        F(int, n7, 8) = 4;
        fn_80100168(n8, players[i]);
        F(int, n4, 8) = 0x11;
        F(int, n5, 8) = 0x12;
        F(char*, n5, 0x1c) = players[i];
        F(float, n5, 0x20) = 0.0f;
        F(float, n5, 0x24) = 0.5f;
        F(float, n5, 0x28) = 0.0f;
        F(float, n5, 0x10) = -0.5f;
        F(int, n1, 8) = 1;
        fn_80101320(n1, players[i], 3.0f, 1.0f, 0.0f);
        F(int, n1, 0x5c) = 1;
        F(int, n3, 8) = 3;
        F(char*, n3, 0x34) = players[i];
        F(float, n3, 0x38) = 3.0f;
        F(float, n3, 0x3c) = 3.0f;
        F(float, n3, 0x40) = 4.0f;
        F(float, n3, 0x44) = 7.0f;
        F(float, n3, 0x48) = 1.0f;
        F(float, n3, 0x4c) = 0.5f;
        F(int, n11, 8) = 10;
        F(char*, n11, 0x10) = players[i];
        fn_800FC350(n11);
        F(int, n12, 8) = 0xb;
        fn_800FF80C(n12);
        F(int, n13, 8) = 0xc;
        F(int, n14, 8) = 0xd;
        F(char*, n14, 0x10) = players[i];
        F(int, n15, 8) = 0xe;
        F(char*, n15, 0x10) = players[i];
        F(int, n9, 8) = 6;
        fn_80102178(n9, players[i]);
        F(int, n17, 8) = 0x10;
        F(char*, n17, 0x10) = players[i];
        F(char*, n2, 0x34) = players[i];
        F(int, n2, 8) = 2;
        F(int, n6, 8) = 0x14;
        F(int, n10, 8) = 9;
        F(int, n16, 8) = 0xf;
        F(int, self, 0x3868) = 10;
        F(int, self, 0x386c) = 0;
        fn_80106D1C(n16, 12, 0.0f);
        // camera behaviours by level
        int full = 0, base = 0;
        switch (F(int, F(char*, self, 0x3a0), 4)) {
        case 2: case 8: case 0x15: case 0x26: case 0x27:
            full = 1;
            break;
        case 0x14:
            base = 1;
            break;
        case 0x19: case 0x1a: case 0x1b:
            F(int, self, 0x3868) = 0xe;
            break;
        case 0x1c:
            F(int, self, 0x3868) = 0x10;
            break;
        case 0x34:
            switch (F(int, F(char*, self, 0x3a0), 0x20)) {
            case 5:
                F(int, self, 0x3868) = 10;
                if (fn_8005F8AC()) fn_8005F8AC()->V3f8();
                break;
            case 1: case 7:
                F(int, self, 0x3868) = 10;
                break;
            }
            break;
        default:
            F(int, self, 0x3868) = 10;
            break;
        }
        if (full) {
            F(int, self, 0x3868) = 0xf;
            char* o = Behaviour(0xc, lbl_8036B148);
            F(char*, o, 8) = players[i];
            fn_80106BA0(n16, 3, o, 1.0f, 0.0f);
            o = Behaviour(0x20, lbl_8036E7C8);
            F(float, o, 8) = 0.06f; F(float, o, 0xc) = 0.9f; F(float, o, 0x10) = 1.8f;
            fn_80106BA0(n16, 7, o, 1.0f, 0.0f);
            o = Behaviour(0x4c, lbl_8036E788);
            F(float, o, 8) = 0.5f;
            F(int, o, 0x48) = fn_801CE3A8(lbl_80405780, lbl_8034B93C, -1);
            fn_80106BA0(n16, 4, o, 1.0f, 0.0f);
            o = Behaviour(0x20, lbl_8036E7C8);
            F(float, o, 8) = 0.1f; F(float, o, 0xc) = 0.9f; F(float, o, 0x10) = 1.0f;
            fn_80106BA0(n16, 5, o, 1.0f, 0.0f);
            o = Behaviour(0x20, lbl_8036E7C8);
            F(float, o, 8) = 0.1f; F(float, o, 0xc) = 0.8f; F(float, o, 0x10) = 1.0f;
            fn_80106BA0(n16, 6, o, 1.0f, 0.0f);
            o = Behaviour(0x54, lbl_8036E788);
            F(float, o, 8) = 1.0f;
            F(int, o, 0x48) = fn_801CE3A8(lbl_80405780, lbl_8034B93C, -1);
            F(GP(char)*, o, 4) = (GP(char)*)lbl_8036E768;
            F(float, o, 0x4c) = 2.1f; F(float, o, 0x50) = 0.75f;
            fn_80106BA0(n16, 10, o, 1.0f, 0.0f);
            o = Behaviour(0x10, lbl_8036E7A8);
            F(float, o, 8) = 2.0f; F(float, o, 0xc) = 0.0f;
            fn_80106BA0(n16, 2, o, 0.5f, 0.0f);
        }
        if (full || base) {
            char* o = Behaviour(0xc, lbl_8036E7E8);
            F(char*, o, 8) = players[i];
            fn_80106BA0(n16, 0, o, 1.0f, 0.0f);
            o = Behaviour(0x10, lbl_8036E808);
            F(float, o, 0xc) = 12.0f;
            F(char*, o, 8) = lbl_80351D04;
            fn_80106BA0(n16, 1, o, 1.0f, 0.0f);
            o = Behaviour(0x10, lbl_8036E808);
            F(char*, o, 8) = lbl_80351CFC;
            F(float, o, 0xc) = -2.0f;
            fn_80106BA0(n16, 2, o, 0.5f, 0.0f);
        }
        char* pl = lbl_8040572C + i * 0xe0;
        F(int, self, 0x3870) = F(int, self, 0x386c);
        if (fn_80214620(pl + 0x70, F(int, self, 0x3868))) {
            F(float, pl, 0x8c) = 0.0f;
            if (F(int, pl, 0x84)) {
                F(float, pl, 0x8c) = F(float, pl, 0x88);
                for (int k = 0; k < 3; k++) F(int, pl, 0x94 + k * 4) = F(int, pl, 0x40 + k * 4);
                for (int k = 0; k < 9; k++) F(float, pl, 0xa0 + k * 4) = F(float, pl, 0x4c + k * 4);
            }
        }
        fn_8010F108(players[i], 1);
    }
    fn_801CD4A8(self + 0x3818, lbl_8040572C, lbl_80351E48);
    if (F(int, F(char*, self, 0x3a0), 0x18) == 2) fn_801CD4EC(self + 0x3818, 1, lbl_8040572C + 0xe0);
    fn_802808FC(lbl_803D61C4, F(int, F(char*, self, 0x3a0), 0x18), lbl_80351E54);
    fn_802809E4(lbl_803D61C4, 0, lbl_8040572C);
    if (F(int, F(char*, self, 0x3a0), 0x18) == 2) fn_802809E4(lbl_803D61C4, 1, lbl_8040572C + 0xe0);
    return 1;
}

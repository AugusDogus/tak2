#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x804055C4=0x92300000,0x9256ca2c=0,0x8040571c=0x92600000 PPC_RET=fn_80261108=1,fn_802CE0CC=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x804055C4=0x92300000,0x9256ca2c=0xfffffb2e,0x9256cd80=0 PPC_RETSEQ=fn_80261108=0/1 PPC_RET=fn_802CE0CC=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x804055C4=0x92300000,0x9256ca2c=0xfffffb2e,0x9256cd80=1,0x804055C8=1 PPC_RET=fn_80261108=0,fn_802CE0CC=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x804055C4=0x92300000,0x9256ca2c=0xffffe9d2,0x9256cd80=1,0x804055C8=0 PPC_RET=fn_80261108=0,fn_802CE0CC=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x804055C4=0x92300000,0x9256ca2c=5,0x9256cd80=0,0x804055C8=0 PPC_RET=fn_80261108=0,fn_802CE0CC=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x804055C4=0x92300000,0x9256ca2c=5,0x9256cd80=0,0x804055C8=0 PPC_RET=fn_80261108=0,fn_802CE0CC=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
// Menu widget (vptr +0x198): only the input slots called here are named (by offset).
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
    virtual void V378();   // +0x378
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void V3a8();   // +0x3a8
    virtual void V3b0();   // +0x3b0
    virtual void V3b8();   // +0x3b8
    virtual void V3c0();   // +0x3c0
    virtual void V3c8();   // +0x3c8
    virtual void V3d0();   // +0x3d0
    virtual void V3d8();   // +0x3d8
    virtual void V3e0();   // +0x3e0
};
struct Pad {
    char data[0xe8];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void SetRumble(int);           // +0x58
};
struct PadMgr {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5();
    virtual int Connected(int);            // +0x38
    virtual void s7(); virtual void s8(); virtual void s9();
    virtual Pad* Get(int);                 // +0x58
};
extern "C" {
extern GP(PadMgr) lbl_804055C4;
extern S32 lbl_804055C8;
extern GP(char) lbl_80405788;
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern S32 lbl_804050E8;
extern S32 lbl_803D5298;
extern S32 lbl_80405C50;
extern char lbl_803D525C[];              // game clock (+0xc frame ms, +0x3c mode)
extern char lbl_80399440[];              // level table (0x34-byte entries, flags at +0x20)
extern S32 lbl_8039A58C[8];              // last eight button masks (ring)
extern S32 lbl_8039A56C[8];              // cheat sequence
extern S32 lbl_80404F50;
extern char lbl_8034C650[], lbl_8034C63C[];
int fn_80261108(char*);
int fn_802CE0CC(char*);                  // dialog open
void fn_802D24E4(char*, int tex, int id, int, int, int);
void fn_802D3024(char*, float, float);
void fn_802D32EC(char*, float, float, float, float);
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
void fn_802D3130(char*, float, float);
void fn_802CED8C(char*, float, float, float, float);
void fn_802CEDB0(char*, float, float, float);
float fn_802D405C(char*);
void fn_802D8B10(char*, float);
void fn_802CEE10(char*, int, int, int, int);
void fn_802CDA1C(char*, int, float);
void fn_802CD864(char*, int);
void fn_802D31F4(char*, int);
void fn_802D2A60(char*);
void fn_802D259C(char*);
void fn_800682D0(char*, int, int, int);
char* fn_8004F378(int);
void fn_802CED68(char*, char*);
void fn_802CDD90(char*, int, float);
void fn_8003CD30(int);
void fn_802D3010(char*, F32*, F32*); // out a2=1 a3=1
int fn_8003D4A0(int);
int fn_8003D5C8(int);
int fn_8003CD40(int);
int fn_8003CDCC(int);
int fn_8003CE3C(int);
int fn_8003CEC8(int);
int fn_8003CF38(int);
int fn_8003CFC4(int);
int fn_8003D034(int);
int fn_8003D0C0(int);
int fn_8003D130(int);
int fn_8003D1BC(int);
int fn_8003D274(int);
void fn_8003CD24(int);
int fn_80063098(char*);
int fn_80062A14(char*);
void fn_800636C8(char*);
void fn_8006340C(char*);
void fn_80063500(char*);
void fn_800635DC(char*);
void fn_80063650(char*);
void fn_80063924(char*);
void fn_800637C0(char*);
void fn_8006871C(char*, int);
void fn_8025B510(char*, int);
int fn_80299860(int);
int fn_80299838(int);
int fn_802CF198(char*);
void fn_802CF1E4(char*, int);
void fn_801AB17C(Pad*);
void fn_801C09A4(const char*, int, float, float);
void fn_80054A80(char*, int, char*, int);
void fn_8005ED7C(char*);
void fn_8005E49C(char*, int);
}
static inline int Pressed(void* s, int off) {
    int r = 0;
    if (!F(S32, s, off)) r = F(S32, s, off + 4) == 1;
    return r;
}
static inline char* Level() { return F(GP(char), lbl_80404F64, 0x3a0); }
static inline unsigned LevelFlags() { return F(U32, lbl_80399440 + 0x20, F(S32, Level(), 4) * 0x34); }
static inline Wd* W(char* p) { return (Wd*)p; }
// key repeat: act on press (timer 1 s), then every 0.15 s while held and `ok`
#define REPEAT(press, held, act, T, ok)   /* press/held/act are calls (a bare function name would be a function address to the port converter) */                                          \
    if (press) {                                                              \
        act;                                                                     \
        T = 1.0f;                                                                \
    } else if (!(T <= 0.0f)) {                                                   \
        if ((ok) && held) {                                                   \
            T -= (float)F(U32, lbl_803D525C, 0xc) * 0.001f;                  \
            if (!(T > 0.0f)) {                                                   \
                act;                                                             \
                T = 0.15f;                                                       \
            }                                                                    \
        } else {                                                                 \
            T = 0.0f;                                                            \
        }                                                                        \
    }

// Pause/menu input: the "controller removed" dialog (id -1234: opened with the message for the
// missing device, rumble off; closed when all are back), the fade overlay while it is up, then
// per pad: the list widget at +0x276e0 (select / cancel, four auto-repeating directions), the
// pause toggle, the confirm dialogs (+0x118b0, +0x1c558; cheat sequence on the quit dialog), the
// widget at +0x6cf08, and the item picker (+0x757c8 list).
extern "C" void fn_8005B448(char* self)
{
    int a = fn_80261108(lbl_80405788);
    int b = fn_80261108(lbl_80405788 + 0xcc);
    int c = lbl_804055C8;
    Pad* rp = lbl_804055C4->Get(0);
    char* D = self + 0x61f28;
    if (a || b || c) {
        if (!fn_802CE0CC(D)) {
            fn_802D24E4(D, F(S32, self, 0x19c), 9, 0, 1, 1);
            fn_802D3024(D, 0.5f, 0.5f);
            fn_802D32EC(D, 0.0f, 0.0f, 0.0f, 0.0f);
            float w = fn_802D2388() * 0.7f;
            fn_802D3130(D, w, fn_802D23D4() * 0.575f);
            fn_802CED8C(D, 1.0f, 0.75f, 0.3f, 1.0f);
            fn_802CEDB0(D, 32.0f, -4.0f, 0.5f);
            fn_802D8B10(self + 0x67ba8, fn_802D405C(D) - 40.0f);
            fn_802CEE10(D, 1, 0xff, 2, 2);
            fn_802CDA1C(D, 0, 0.0f);
            fn_802CD864(D, 1);
            fn_802D31F4(D, 0xfe00);
            F(S32, D, 0xab04) = -1234;
            fn_802D2A60(D);
            lbl_80405C50 = lbl_803D5298;
            if (lbl_80405C50) fn_800682D0(lbl_80404F64, 1, 0, 0);
            rp->SetRumble(0);
        }
        int src;
        if (a) src = a;
        else if (b) src = b;
        else src = c;
        fn_802CED68(D, fn_8004F378(src));
    } else if (fn_802CE0CC(D) && F(S32, D, 0xab04) == -1234) {
        fn_802CDD90(D, 0, 0.0f);
        rp->SetRumble(1);
        if (lbl_80405C50) fn_800682D0(lbl_80404F64, 0, 0, 0);
    }
    if (fn_802CE0CC(D) && F(S32, D, 0xab04) == -5678) fn_8003CD30(0);
    else fn_8003CD30(1);
    char* ov = self + 0x6cd6c;
    if (fn_802CE0CC(D) && F(S32, D, 0xab04) == -1234) {
        if (!F(S32, self, 0x6cd80)) {
            fn_802D24E4(ov, F(S32, self, 0x19c), 0x12345678, 0, 1, 1);
            float w = fn_802D2388();
            fn_802D3130(ov, w, fn_802D23D4());
            fn_802D32EC(ov, 0.0f, 0.0f, 0.0f, 1.0f);
            fn_802D31F4(ov, F(S32, self, 0x62038) - 1);
            fn_802D2A60(ov);
        }
    } else if (F(S32, self, 0x6cd80)) {
        fn_802D259C(ov);
    }
    fn_802D23D4();
    float x, y;
    fn_802D3010(self + 0x27068, &x, &y);   // out a2=1 a3=1
    fn_802D3010(self + 0x27204, &x, &y);   // out a2=1 a3=1
    fn_802D3010(self + 0x273a0, &x, &y);   // out a2=1 a3=1
    int n1 = 1;
    unsigned fl = LevelFlags();
    if ((fl & 0x80) && F(S32, Level(), 4) != 0x2a && F(S32, lbl_80404EDC, 0xf0)) n1 = 2;
    int n2 = 1;
    if ((LevelFlags() & 0x80) && F(S32, lbl_80404EDC, 0xf0)) n2 = 2;
    if (F(S32, self, 0x8ae00) != -1) n1 = 0;
    char* L = self + 0x276e0;
    char* D3 = self + 0x118b0;
    char* D2 = self + 0x1c558;
    for (int i = 0; i < n1; i++) {
        char* pd;
        if (lbl_804055C4->Connected(i)) pd = (char*)lbl_804055C4->Get(i);
        else pd = 0;
        if (!pd) continue;
        int pause = fn_8003D4A0(i);
        fn_8003D5C8(i);
        if (!(LevelFlags() & 0x80) && Pressed(pd, 0x78) && F(S32, Level(), 0x20) == 7 &&
            !F(S32, self, 0x6cf28)) {
            if (!F(S32, self, 0x6cf14)) F(F32, self, 0x27064) = 3.0f;
            W(self)->V3c8();
        }
        if (fn_80063098(L) && (n2 != 2 || F(S32, lbl_80404EDC, 0xc0) == i)) {
            if (Pressed(pd, 0x40)) {
                if (fn_80062A14(L)) {
                    fn_8006871C(lbl_80404F64, 0);
                    fn_8025B510(lbl_80405788, 0);
                    F(S32, F(GP(char), lbl_80404F64, 0x388c), 0x6cf28) = 1;
                    W(F(GP(char), lbl_80404F64, 0x388c))->V3b0();
                } else {
                    fn_800636C8(L);
                }
            } else {
                REPEAT(fn_8003CD40(i), fn_8003CDCC(i), fn_8006340C(L), F(F32, self, 0x8adf0), F(S32, L, 0x1b4) != 0)
                REPEAT(fn_8003CE3C(i), fn_8003CEC8(i), fn_80063500(L), F(F32, self, 0x8adf4), F(S32, L, 0x1b4) != 0)
                REPEAT(fn_8003CF38(i), fn_8003CFC4(i), fn_800635DC(L), F(F32, self, 0x8adfc), F(S32, L, 0x1b4) == 0)
                REPEAT(fn_8003D034(i), fn_8003D0C0(i), fn_80063650(L), F(F32, self, 0x8adf8), F(S32, L, 0x1b4) == 0)
                if (Pressed(pd, 0x30)) fn_80063924(L);
                if (Pressed(pd, 0x38)) fn_800637C0(L);
            }
        }
        // pause button
        if (pause) {
            char* lv = Level();
            if (F(S32, lv, 0x20) == 7 && !F(S32, self, 0x6cf28) && !lbl_804050E8 && F(S32, lv, 4) != 0x2a &&
                !fn_80299860(0)) {
                int r = fn_80299838(0);
                if (!r) {
                    fn_8003CD24(0);
                    if (fn_802CE0CC(D3)) {
                        F(S32, self, 0x6cf28) = r;
                        fn_800682D0(lbl_80404F64, 0, 0, 1);
                    } else if (!F(S32, self, 0x6cf28)) {
                        if (!(F(U32, F(GP(char), lbl_80404EDC, 0x54a0), 0x4c) & 0x8000)) {
                            W(self)->V378();
                            fn_800682D0(lbl_80404F64, 1, 1, 1);
                        }
                    } else if (fn_802CE0CC(D2)) {
                        fn_802CF1E4(D2, fn_802CF198(D2));
                    }
                    continue;
                }
            }
        }
        if (fn_802CE0CC(D3) || fn_802CE0CC(D2)) {
            char* act = D3;
            if (fn_802CE0CC(D2)) act = D2;
            if (n2 == 2 && F(S32, lbl_80404EDC, 0xc0) != i) continue;
            if (pause && fn_802CE0CC(D3)) {
                F(S32, self, 0x6cf28) = 0;
                F(S32, lbl_80404EDC, 0xc0) = -1;
                fn_800682D0(lbl_80404F64, 0, 0, 1);
                for (unsigned j = 0; j < F(U32, Level(), 0x10); j++)
                    fn_801AB17C(lbl_804055C4->Get(j));
            } else if (fn_8003D1BC(i)) {
                W(act)->V3d8();
            }
            if (fn_8003CD40(i)) {
                fn_801C09A4(lbl_8034C650, 0, 1.0f, 2.0f);
                W(act)->V3b0();
            }
            if (fn_8003CE3C(i)) {
                fn_801C09A4(lbl_8034C63C, 0, 1.0f, 0.0f);
                W(act)->V3b8();
            }
            if (fn_8003CF38(i)) W(act)->V3c0();
            if (fn_8003D034(i)) W(act)->V3c8();
            if (fn_802CE0CC(D3) && F(S32, Level(), 0x20) == 7 && !F(S32, lbl_803D525C, 0x3c)) {
                int m = 0;
                if (Pressed(pd, 0x20)) m = 1;
                if (Pressed(pd, 0x10)) m |= 2;
                if (Pressed(pd, 0x8)) m |= 4;
                if (Pressed(pd, 0x18)) m |= 8;
                if (Pressed(pd, 0x40)) m |= 0x10;
                if (Pressed(pd, 0x30)) m |= 0x20;
                if (Pressed(pd, 0x28)) m |= 0x40;
                if (Pressed(pd, 0x38)) m |= 0x80;
                if (Pressed(pd, 0x70)) m |= 0x100;
                if (Pressed(pd, 0x68)) m |= 0x200;
                if (m) {
                    lbl_8039A58C[lbl_80404F50 % 8] = m;
                    int n = ++lbl_80404F50;
                    for (int k = 0; k <= 7; k++) {
                        if (!(lbl_8039A56C[k] & lbl_8039A58C[(n + k) % 8])) break;
                        if (k == 7) F(S32, lbl_80404EDC, 0x104) ^= 1;
                    }
                }
            }
            fn_8003D5C8(i);
            if (fn_8003D130(i)) W(act)->V3d0();
            continue;
        }
        if (F(S32, self, 0x6f40)) {
            if (fn_8003D130(i)) {
                W(self)->V3a8();
                fn_800682D0(lbl_80404F64, 0, 0, 1);
            }
            continue;
        }
        if (F(GP(char), self, 0x6cf08)) {
            if (fn_8003CD40(i)) W(F(GP(char), self, 0x6cf08))->V3a8();
            if (fn_8003CE3C(i)) W(F(GP(char), self, 0x6cf08))->V3b0();
            if (fn_8003CF38(i)) W(F(GP(char), self, 0x6cf08))->V3b8();
            if (fn_8003D034(i)) W(F(GP(char), self, 0x6cf08))->V3c0();
            if (fn_8003D130(i)) W(F(GP(char), self, 0x6cf08))->V3c8();
            if (fn_8003D1BC(i)) W(F(GP(char), self, 0x6cf08))->V3d0();
            if (fn_8003D4A0(i)) W(F(GP(char), self, 0x6cf08))->V3d8();
            if (fn_8003D5C8(i)) W(F(GP(char), self, 0x6cf08))->V3e0();
            continue;
        }
        if (fn_802CE0CC(D) && F(S32, D, 0xab04) == -5677) {
            if (fn_8003D130(i)) W(D)->V3d0();
            continue;
        }
        if (!F(S32, self, 0x6d884)) continue;
        // item picker
        if (fn_8003D130(i)) {
            GP(char)* items = F(GP(char)*, self, 0x757c8);
            if (items) {
                char* e = items[F(S32, self, 0x757d0)];
                fn_80054A80(lbl_80404EDC + 0x15c, F(S32, e, 0x38), e + 0x18, 2);
            }
            fn_8005ED7C(self);
            continue;
        }
        int r;
        if (fn_8003CD40(i) || (r = fn_8003CF38(i)) != 0) {
            if (--F(S32, self, 0x757d0) < 0) F(S32, self, 0x757d0) = F(S32, self, 0x757cc) - 1;
        } else if (fn_8003CE3C(i) || fn_8003D034(i)) {
            if (++F(S32, self, 0x757d0) >= F(S32, self, 0x757cc)) F(S32, self, 0x757d0) = r;
        } else {
            if (fn_8003D1BC(i)) {
                F(S32, self, 0x6cf24) = 1;
            } else if (F(S32, self, 0x6cf24) && !fn_8003D274(i)) {
                fn_8005ED7C(self);
            }
            continue;
        }
        fn_8005E49C(self, F(S32, self, 0x757d4));
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92320040=0,0x92320044=1,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=1,fn_80062A14=1,fn_8003D4A0=0 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92320040=0,0x92320044=1,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=1,fn_80062A14=0,fn_8003D4A0=0 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92320040=1,0x92320030=0,0x92320034=1,0x92320038=0,0x9232003c=1,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=1,fn_8003D4A0=0,fn_8003CD40=1,fn_8003CE3C=1,fn_8003CF38=1,fn_8003D034=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92320040=1,0x9256ca2c=0,0x92527894=1,0x9258adf0=0x3f800000,0x9258adf4=0x3dcccccd,0x9258adf8=0x3f800000,0x9258adfc=0x3f800000 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=1,fn_8003D4A0=0,fn_8003CD40=0,fn_8003CE3C=0,fn_8003CF38=0,fn_8003D034=0,fn_8003CDCC=1,fn_8003CEC8=1,fn_8003CFC4=1,fn_8003D0C0=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92320040=1,0x9256ca2c=0,0x92527894=0,0x9258adf0=0x3f800000,0x9258adf4=0x3dcccccd,0x9258adf8=0x3c23d70a,0x9258adfc=0x3f800000 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=1,fn_8003D4A0=0,fn_8003CD40=0,fn_8003CE3C=0,fn_8003CF38=0,fn_8003D034=0,fn_8003CDCC=1,fn_8003CEC8=0,fn_8003CFC4=1,fn_8003D0C0=0 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x9256cf28=0,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_80063098=0,fn_8003D4A0=1,fn_80299860=0,fn_80299838=0 PPC_RETSEQ=fn_802CE0CC=0/0/0/1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x9256cf28=0,0x9256ca2c=0,0x927054a0=0x92900000,0x9290004c=0 PPC_RET=fn_80261108=0,fn_80063098=0,fn_8003D4A0=1,fn_80299860=0,fn_80299838=0 PPC_RETSEQ=fn_802CE0CC=0/0/0/0 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x9256cf28=1,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_80063098=0,fn_8003D4A0=1,fn_80299860=0,fn_80299838=0 PPC_RETSEQ=fn_802CE0CC=0/0/0/0/1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x9256cf28=0,0x9256ca2c=0xfffffb2e,0x9256cd80=0,0x92320020=0,0x92320024=1,0x92320010=0,0x92320014=1,0x92320008=0,0x9232000c=1,0x92320018=0,0x9232001c=1,0x92320040=0,0x92320044=1,0x92320030=0,0x92320034=1,0x92320028=0,0x9232002c=1,0x92320038=0,0x9232003c=1,0x92320070=0,0x92320074=1,0x92320068=0,0x9232006c=1,0x80404F50=3,0x92600010=2 PPC_RET=fn_80261108=0,fn_802CE0CC=1,fn_8003D4A0=1,fn_80299860=1,fn_8003D1BC=1,fn_8003CD40=1,fn_8003CE3C=1,fn_8003CF38=1,fn_8003D034=1,fn_8003D130=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x9256cf28=0,0x9256ca2c=0xfffffb2e,0x9256cd80=1,0x92320020=1 PPC_RET=fn_80261108=0,fn_802CE0CC=1,fn_8003D4A0=0,fn_8003D1BC=1,fn_8003CD40=0,fn_8003CE3C=0,fn_8003CF38=0,fn_8003D034=0,fn_8003D130=0 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92600004=2,0x803994c8=0x80,0x927000f0=1,0x927000c0=1,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_802CE0CC=1,fn_8003D4A0=0 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92600004=2,0x803994c8=0x80,0x927000f0=1,0x927000c0=0,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_802CE0CC=1,fn_8003D4A0=0,fn_8003D1BC=0,fn_8003CD40=0,fn_8003CE3C=0,fn_8003CF38=0,fn_8003D034=0,fn_8003D130=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92320078=0,0x9232007c=1,0x9256cf28=0,0x9256cf14=0,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=1,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0x92a00000,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0,fn_8003CD40=1,fn_8003CE3C=1,fn_8003CF38=1,fn_8003D034=1,fn_8003D130=1,fn_8003D1BC=1,fn_8003D4A0=1,fn_8003D5C8=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0,0x9256ca2c=0xffffe9d3 PPC_RET=fn_80261108=0,fn_802CE0CC=1,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0,0x9256ca2c=0,0x9256d884=1,0x925757c8=0x92800000,0x925757d0=0,0x92800000=0x92810000,0x925757cc=3 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0,0x9256ca2c=0,0x9256d884=1,0x925757c8=0x92800000,0x925757d0=0,0x92800000=0x92810000,0x925757cc=3 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=0,fn_8003CD40=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0,0x9256ca2c=0,0x9256d884=1,0x925757c8=0x92800000,0x925757d0=0,0x92800000=0x92810000,0x925757cc=3 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=0,fn_8003CD40=0,fn_8003CF38=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0,0x9256ca2c=0,0x9256d884=1,0x925757c8=0x92800000,0x925757d0=2,0x92800000=0x92810000,0x925757cc=3 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=0,fn_8003CD40=0,fn_8003CF38=0,fn_8003CE3C=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0,0x9256ca2c=0,0x9256d884=1,0x925757c8=0x92800000,0x925757d0=0,0x92800000=0x92810000,0x925757cc=3 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=0,fn_8003CD40=0,fn_8003CF38=0,fn_8003CE3C=0,fn_8003D034=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0,0x9256ca2c=0,0x9256d884=1,0x925757c8=0x92800000,0x925757d0=0,0x92800000=0x92810000,0x925757cc=3 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=0,fn_8003CD40=0,fn_8003CF38=0,fn_8003CE3C=0,fn_8003D034=0,fn_8003D1BC=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0,0x9256ca2c=0,0x9256d884=1,0x925757c8=0x92800000,0x925757d0=0,0x92800000=0x92810000,0x925757cc=3,0x9256cf24=1 PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=0,fn_8003CD40=0,fn_8003CF38=0,fn_8003CE3C=0,fn_8003D034=0,fn_8003D1BC=0,fn_8003D274=0 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x9256cf28=0,0x9256ca2c=0xfffffb2e,0x9256cd80=0,0x92320020=0,0x92320024=1,0x92320010=0,0x92320014=1,0x92320008=0,0x9232000c=1,0x92320018=0,0x9232001c=1,0x92320040=0,0x92320044=1,0x92320030=0,0x92320034=1,0x92320028=0,0x9232002c=1,0x92320038=0,0x9232003c=1,0x92320070=0,0x92320074=1,0x92320068=0,0x9232006c=1,0x80404F50=0xfffffffd,0x8039a58c=0x3ff,0x8039a590=0x3ff,0x8039a594=0x3ff,0x8039a598=0x3ff,0x8039a59c=0x3ff,0x8039a5a0=0x3ff,0x8039a5a4=0x3ff,0x8039a5a8=0x3ff,0x92600010=2 PPC_RET=fn_80261108=0,fn_802CE0CC=1,fn_8003D4A0=1,fn_80299860=1,fn_8003D1BC=1,fn_8003CD40=1,fn_8003CE3C=1,fn_8003CF38=1,fn_8003D034=1,fn_8003D130=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x9256cf28=0,0x9256ca2c=0 PPC_RET=fn_80261108=0,fn_80063098=0,fn_8003D4A0=1,fn_80299860=0,fn_80299838=0 PPC_RETSEQ=fn_802CE0CC=0/0/0/0/1  PPC_AFTER=fn_8003CD24:0x9256cf28+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92320040=1,0x9256ca2c=0,0x92527894=0,0x9258adf0=0x3f800000,0x9258adf4=0x3dcccccd,0x9258adf8=0x3c23d70a,0x9258adfc=0x3c23d70a PPC_RET=fn_80261108=0,fn_802CE0CC=0,fn_80063098=1,fn_8003D4A0=0,fn_8003CD40=0,fn_8003CE3C=0,fn_8003CF38=0,fn_8003D034=0,fn_8003CDCC=1,fn_8003CEC8=0,fn_8003CFC4=1,fn_8003D0C0=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x9256cf28=0,0x9256ca2c=0xfffffb2e,0x9256cd80=0,0x92320020=0,0x92320024=1,0x92320010=0,0x92320014=1,0x92320008=0,0x9232000c=1,0x92320018=0,0x9232001c=1,0x92320040=0,0x92320044=1,0x92320030=0,0x92320034=1,0x92320028=0,0x9232002c=1,0x92320038=0,0x9232003c=1,0x92320070=0,0x92320074=1,0x92320068=0,0x9232006c=1,0x80404F50=3,0x92600010=2 PPC_RET=fn_80261108=0,fn_802CE0CC=1,fn_8003D4A0=1,fn_80299860=1,fn_8003D1BC=1,fn_8003CD40=1,fn_8003CE3C=1,fn_8003CF38=1,fn_8003D034=1,fn_8003D130=1 
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x92506f40=0,0x9256cf08=0,0x9256ca2c=0xffffe9d3 PPC_RET=fn_80261108=0,fn_80063098=0,fn_8003D4A0=0,fn_8003D130=1  PPC_RETSEQ=fn_802CE0CC=1/1/1/0/0/1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_VRET=0x92320000 PPC_POKE=0x9258ae00=0xffffffff,0x804055C4=0x92300000,0x92300000=0x92310000,0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x80399494=0,0x92600020=7,0x80404EDC=0x92700000,0x927000f0=0,0x804055C8=0,0x804050E8=0,0x803D5268=200,0x803D5298=0,0x9256cf28=0,0x9256ca2c=0xfffffb2e,0x9256cd80=0,0x92320020=0,0x92320024=1,0x92320010=0,0x92320014=1,0x92320008=0,0x9232000c=1,0x92320018=0,0x9232001c=1,0x92320040=0,0x92320044=1,0x92320030=0,0x92320034=1,0x92320028=0,0x9232002c=1,0x92320038=0,0x9232003c=1,0x92320070=0,0x92320074=1,0x92320068=0,0x9232006c=1,0x80404F50=3,0x8039a58c=0x3ff,0x8039a590=0x3ff,0x8039a594=0x3ff,0x8039a598=0x3ff,0x8039a59c=0x3ff,0x8039a5a0=0x3ff,0x8039a5a4=0x3ff,0x8039a5a8=0x3ff,0x92600010=2 PPC_RET=fn_80261108=0,fn_802CE0CC=1,fn_8003D4A0=1,fn_80299860=1,fn_8003D1BC=1,fn_8003CD40=1,fn_8003CE3C=1,fn_8003CF38=1,fn_8003D034=1,fn_8003D130=1 

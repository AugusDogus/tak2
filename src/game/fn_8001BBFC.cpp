#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x80399460=0x80,0x803D5298=0
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x80399460=0x80,0x803D5298=1,0x803D529C=3
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x80399460=0x80,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x80399460=0x80,0x803D5298=5
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern GP(char) lbl_804055C4;              // controller manager
extern GP(char) lbl_80405788;
extern char lbl_803D525C[];             // frame timing (+0x28 time scale, +0x3c mode, +0x40 n)
extern float lbl_803468FC[], lbl_80346900[], lbl_80346904[], lbl_80346908[];
extern char lbl_803468C4[], lbl_803468D0[], lbl_803468EC[], lbl_803468F4[];
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo lbl_80399440[];
void fn_8025B510(void*, int);
void fn_802605D0(void*, float);
void fn_801C0F1C(void);
void fn_80266860(void);
void fn_80066AC8(void*, int);
void fn_80070AF0(void);
void fn_8005CBE4(void);
}
struct Rumble {
    char pad[0xe8];
    virtual void R0();
    virtual void R1();
    virtual void R2();
    virtual void R3();
    virtual void R4();
    virtual void R5();
    virtual void R6();
    virtual void Stop(int);              // +0x40
};
struct PadMgr {
    virtual void P0();
    virtual void P1();
    virtual void P2();
    virtual void P3();
    virtual void P4();
    virtual void P5();
    virtual void P6();
    virtual void P7();
    virtual void P8();
    virtual void P9();
    virtual Rumble* Get(int);            // +0x58
};
struct Menu {
    char pad[0x198];
    virtual void M0();
    virtual void M1();
    virtual void M2();
    virtual void M3();
    virtual void M4();
    virtual void M5();
    virtual void M6();
    virtual void M7();
    virtual void M8();
    virtual void M9();
    virtual void M10();
    virtual void M11();
    virtual void M12();
    virtual void M13();
    virtual void M14();
    virtual void M15();
    virtual void M16();
    virtual void M17();
    virtual void M18();
    virtual void M19();
    virtual void M20();
    virtual void M21();
    virtual void M22();
    virtual void M23();
    virtual void M24();
    virtual void M25();
    virtual void M26();
    virtual void M27();
    virtual void M28();
    virtual void M29();
    virtual void M30();
    virtual void M31();
    virtual void M32();
    virtual void M33();
    virtual void M34();
    virtual void M35();
    virtual void M36();
    virtual void M37();
    virtual void M38();
    virtual void M39();
    virtual void M40();
    virtual void M41();
    virtual void M42();
    virtual void M43();
    virtual void M44();
    virtual void M45();
    virtual void M46();
    virtual void M47();
    virtual void M48();
    virtual void M49();
    virtual void M50();
    virtual void M51();
    virtual void M52();
    virtual void M53();
    virtual void M54();
    virtual void M55();
    virtual void M56();
    virtual void M57();
    virtual void M58();
    virtual void M59();
    virtual void M60();
    virtual void M61();
    virtual void M62();
    virtual void M63();
    virtual void M64();
    virtual void M65();
    virtual void M66();
    virtual void M67();
    virtual void M68();
    virtual void M69();
    virtual void M70();
    virtual void M71();
    virtual void M72();
    virtual void M73();
    virtual void M74();
    virtual void M75();
    virtual void M76();
    virtual void M77();
    virtual void M78();
    virtual void M79();
    virtual void M80();
    virtual void M81();
    virtual void M82();
    virtual void M83();
    virtual void M84();
    virtual void M85();
    virtual void M86();
    virtual void M87();
    virtual void M88();
    virtual void M89();
    virtual void M90();
    virtual void M91();
    virtual void M92();
    virtual void M93();
    virtual void M94();
    virtual void M95();
    virtual void M96();
    virtual void M97();
    virtual void M98();
    virtual void M99();
    virtual void M100();
    virtual void M101();
    virtual void M102();
    virtual void M103();
    virtual void M104();
    virtual void M105();
    virtual void M106();
    virtual void M107();
    virtual void M108();
    virtual void M109();
    virtual void M110();
    virtual void M111();
    virtual void Ask(const char*, const char*, const char*, const char*, int, int, void (*)(void), int, int);
};

// Script: on a game-over level (flag 0x80) without a pending +0xdc save, reset the time scale,
// stop rumble on all pads, notify, and open the "Game Over: Restart or Quit" menu; otherwise
// fn_80070AF0.
extern "C" void fn_8001BBFC(void) {
    char* g2 = lbl_80404EDC;
    char* g = lbl_80404F64;
    if (F(int, F(char*, g2, 0xdc), 0x84) == 0 &&
        (lbl_80399440[F(int, F(char*, g, 0x3a0), 0x4)].flags & 0x80)) {
        char* T = lbl_803D525C;
        switch (F(int, T, 0x3c)) {
        case 0:
            F(float, T, 0x28) = lbl_803468FC[0];
            break;
        case 1:
            for (int i = 0; i < F(int, T, 0x40); i++) F(float, T, 0x28) = F(float, T, 0x28) + F(float, T, 0x28);
            break;
        case 2: {
            for (int i = 0; i < F(int, T, 0x40); i++) F(float, T, 0x28) *= lbl_80346900[0];
            break;
        }
        }
        float z = lbl_80346904[0];
        F(int, T, 0x3c) = 0;
        F(float, T, 0x28) = z;
        char* gg = lbl_80404F64;
        F(float, gg, 0x404) = z;
        F(float, gg, 0x3fc) = z;
        fn_8025B510(lbl_80405788, 0);
        fn_802605D0(lbl_80405788, F(float, lbl_80404EDC, 0x140) * lbl_80346908[0]);
        fn_801C0F1C();
        fn_80266860();
        for (unsigned i = 0; i < F(unsigned, F(char*, lbl_80404F64, 0x3a0), 0x10); i++) {
            ((PadMgr*)lbl_804055C4)->Get(i)->Stop(1);
        }
        fn_80066AC8(lbl_80404F64, 0);
        char* g2b = lbl_80404EDC;
        F(int, g2b, 0xc0) = 0;
        F(int, g2b, 0xcc) = 1;
        F(Menu*, lbl_80404F64, 0x388c)->Ask(lbl_803468C4, lbl_803468D0, lbl_803468EC, lbl_803468F4,
                                           0x16b, 0x16c, fn_8005CBE4, 0, 1);
    } else {
        fn_80070AF0();
    }
}

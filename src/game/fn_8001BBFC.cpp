#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x80399460=0x80,0x803D5298=0
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x80399460=0x80,0x803D5298=1,0x803D529C=3
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x80399460=0x80,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x80399460=0x80,0x803D5298=5
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000dc=0x92310000,0x92310084=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;              // globals 2
extern GP(char) lbl_804055C4;              // controller manager
extern GP(char) lbl_80405788;
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo lbl_80399440[];
void fn_8025B510(void*, int);
void fn_802605D0(void*, float);
void fn_801C0F1C(void);
void fn_80266860(void);
void fn_80066AC8(void*, int);
void fn_80070AF0(void*);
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
    virtual void M0(); virtual void M1(); virtual void M2(); virtual void M3(); virtual void M4(); virtual void M5(); virtual void M6(); virtual void M7();
    virtual void M8(); virtual void M9(); virtual void M10(); virtual void M11(); virtual void M12(); virtual void M13(); virtual void M14(); virtual void M15();
    virtual void M16(); virtual void M17(); virtual void M18(); virtual void M19(); virtual void M20(); virtual void M21(); virtual void M22(); virtual void M23();
    virtual void M24(); virtual void M25(); virtual void M26(); virtual void M27(); virtual void M28(); virtual void M29(); virtual void M30(); virtual void M31();
    virtual void M32(); virtual void M33(); virtual void M34(); virtual void M35(); virtual void M36(); virtual void M37(); virtual void M38(); virtual void M39();
    virtual void M40(); virtual void M41(); virtual void M42(); virtual void M43(); virtual void M44(); virtual void M45(); virtual void M46(); virtual void M47();
    virtual void M48(); virtual void M49(); virtual void M50(); virtual void M51(); virtual void M52(); virtual void M53(); virtual void M54(); virtual void M55();
    virtual void M56(); virtual void M57(); virtual void M58(); virtual void M59(); virtual void M60(); virtual void M61(); virtual void M62(); virtual void M63();
    virtual void M64(); virtual void M65(); virtual void M66(); virtual void M67(); virtual void M68(); virtual void M69(); virtual void M70(); virtual void M71();
    virtual void M72(); virtual void M73(); virtual void M74(); virtual void M75(); virtual void M76(); virtual void M77(); virtual void M78(); virtual void M79();
    virtual void M80(); virtual void M81(); virtual void M82(); virtual void M83(); virtual void M84(); virtual void M85(); virtual void M86(); virtual void M87();
    virtual void M88(); virtual void M89(); virtual void M90(); virtual void M91(); virtual void M92(); virtual void M93(); virtual void M94(); virtual void M95();
    virtual void M96(); virtual void M97(); virtual void M98(); virtual void M99(); virtual void M100(); virtual void M101(); virtual void M102(); virtual void M103();
    virtual void M104(); virtual void M105(); virtual void M106(); virtual void M107(); virtual void M108(); virtual void M109(); virtual void M110(); virtual void M111();
    virtual void Ask(const char*, const char*, const char*, const char*, int, int, void (*)(void), int, int);
};

// Frame clock: SetMode undoes the scaling of the old mode, then enters the new one (the entry code of modes 1 and 2 is unused here).
struct Fade {
    char pad[0x28]; F32 level; char pad2c[0x3c - 0x2c]; S32 mode; S32 steps;
    void SetMode(int m, int n = 0)
    {
        switch (mode) {
        case 0: level = 0.017f; break;
        case 1: for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        case 2: for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        }
        switch (m) {
        case 3: mode = 3; break;
        case 0: mode = 0; level = 0.0f; break;
        case 1: mode = 1; steps = n; for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        case 2: mode = 2; steps = n; for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        }
    }
};
extern "C" Fade lbl_803D525C;
struct Info { char pad[4]; S32 level; char pad8[8]; U32 players; };
struct Game {
    char pad[0x3a0]; GP(Info) info; char pad3a4[0x3fc - 0x3a4]; F32 fadeA; F32 pad400; F32 fadeB;
    char pad408[0x388c - 0x408]; GP(Menu) menu;
};
extern "C" GP(Game) lbl_80404F64;              // game globals
struct Globals2 { char pad[0xc0]; S32 fc0, c4, c8, fcc; };

// Script: on a game-over level (flag 0x80) without a pending +0xdc save, reset the time scale,
// stop rumble on all pads, notify, and open the "Game Over: Restart or Quit" menu; otherwise
// fn_80070AF0.
extern "C" void fn_8001BBFC(void) {
    if (F(int, F(char*, lbl_80404EDC, 0xdc), 0x84) == 0 &&
        (lbl_80399440[lbl_80404F64->info->level].flags & 0x80)) {
        lbl_803D525C.SetMode(0);
        lbl_80404F64->fadeB = 0.0f;
        lbl_80404F64->fadeA = 0.0f;
        fn_8025B510(lbl_80405788, 0);
        fn_802605D0(lbl_80405788, F(float, lbl_80404EDC, 0x140) * 0.25f);
        fn_801C0F1C();
        fn_80266860();
        for (unsigned i = 0; i < lbl_80404F64->info->players;) ((PadMgr*)lbl_804055C4)->Get(i++)->Stop(1);
        fn_80066AC8(lbl_80404F64, 0);
        ((Globals2*)lbl_80404EDC)->fcc = 1;
        ((Globals2*)lbl_80404EDC)->fc0 = 0;
        lbl_80404F64->menu->Ask("Game Over", "Restart the Game or Quit?", "Restart", "Quit", 0x16b, 0x16c, fn_8005CBE4, 0, 1);
    } else {
        fn_80070AF0(lbl_80404F64);
    }
}

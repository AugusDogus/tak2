#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern GP(char) lbl_80404EDC;                 // front-end state (+0x516c fader)
extern F32 lbl_803D527C[];                    // game clock
extern const F32 lbl_80364EE4[], lbl_80364EE8[], lbl_80364EEC[], lbl_80364EF0[];
extern char lbl_803D5340[], lbl_80364ED8[];
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_8023B8C8(char*, int, int, int, int);        // play animation
void fn_8005559C(char*, int, int, float);           // fade
void fn_801CA6EC(char*, int, int, char*, char*);    // send event
void fn_801C0BFC(char*, char*, int);                // sound at position
}

struct Fader { void Go(int, int, float) asm("fn_8005559C"); };
struct FrontEnd { char pad[0x516c]; Fader fader; };
#define FE() ((FrontEnd*)lbl_80404EDC)
static inline void Fade(int a, float t) { fn_8005559C(lbl_80404EDC + 0x516c, a, 0, t); }

struct Cut { char pad[0x174]; F32 next; };

static inline void Snd(char* a, char* n) { fn_801C0BFC(n, a + 0x34, 0); }

// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0x0,0x92000164=0,0x80404EDC=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0x0,0x92000164=0x92100000,0x80404EDC=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0x7,0x92000164=0,0x80404EDC=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0x7,0x92000164=0x92100000,0x80404EDC=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0x2,0x92000164=0,0x80404EDC=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0x2,0x92000164=0x92100000,0x80404EDC=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0x8,0x92000164=0,0x80404EDC=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0x8,0x92000164=0x92100000,0x80404EDC=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0xffffffff,0x92000164=0,0x80404EDC=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000150=0xffffffff,0x92000164=0x92100000,0x80404EDC=0x92200000
// Cutscene step: state 0 starts the move/animation and fades (state 2); state 7 sends the event, plays the sound and
// fades back (state 8). +0x174 is the next step time.
extern "C" void fn_80163DAC(char* o) {
    if (F(S32, o, 0x150) == 0) {
        F(S32, o, 0x150) = 2;
        F(F32, o, 0x174) = lbl_803D527C[0] + lbl_80364EE4[0];
        fn_801187FC(F(GP(char), o, 0), 0x5e00, 0, 0, 0, 1);
        fn_8023B8C8(F(GP(char), o, 0x154), 0x200, 0, 0, 0);
        FE()->fader.Go(0, 0, lbl_80364EE8[0]);
        FE()->fader.Go(0x17, 0, lbl_80364EEC[0]);
    }
    if (F(S32, o, 0x150) == 7) {
        char* t = F(GP(char), o, 0x164);
        char* p = 0;
        char* a = F(GP(char), o, 0x154);
        if (t) p = t + 0x194;
        fn_801CA6EC(lbl_803D5340, 0x200b8, 0, a, p);
        Snd(F(GP(char), o, 0x154), lbl_80364ED8);
        F(S32, o, 0x150) = 8;
        ((Cut*)o)->next = lbl_803D527C[0] + lbl_80364EF0[0];
        Fade(0, lbl_80364EE8[0]);
    }
}

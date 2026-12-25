#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)

struct Hud {                            // front-end state
    char pad0[0xac];
    S32 screen;                         // 0xac
    char padb0[4];
    S32 unlockAll;                      // 0xb4
    char padb8[0x10];
    S32 twoPlayer;                      // 0xc8
    char padcc[0x90];
    char unlocks[4];                    // 0x15c
};
extern "C" {
extern GP(Hud) lbl_80404EDC;
extern S32 lbl_80405C38;
extern F32 lbl_80405C34;
extern S32 lbl_803C64B4[];              // per-item selection counters
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
float fn_802D4064(char*);                // widget height
float fn_802D405C(char*);                // widget width
void fn_802D259C(char*);                 // widget reset
void fn_802D24E4(char*, char*, int, int, int, int);   // widget from texture bank entry
void fn_802D3130(char*, float, float);   // size
void fn_802D309C(char*, float, float);   // scale
void fn_802D3024(char*, float, float);
void fn_802D3004(char*, float, float);   // position
void fn_802D30C8(char*, float, float);
void fn_802D30D4(char*);
void fn_802D31F4(char*, int);            // flags
void fn_802D3198(char*, float);
void fn_802D31A0(char*, float);
void fn_802D32EC(char*, float, float, float, float);   // colour
void fn_802D3EEC(char*, int);
void fn_802D2A60(char*);
void fn_802D3DB4(char*);
void fn_802D2620(char*);
void fn_802C7000(char*);
void fn_802C6DA8(char*, float, float);
void fn_802C722C(char*, int);
void* fn_80273AA0(const char*, int, int);
void fn_802C8A1C(char*, int, const char*, void*, int);
void fn_802C8A14(char*, int);
void fn_802C8E28(char*, int, float, float);
void fn_802C8BDC(char*, float, float, float);
void fn_802C8E6C(char*, int, float, float);
void fn_802C8C60(char*, int, float, float, float);
int fn_80054FD4(char*, const char*);     // is the name in the unlock set
}

// Front-end screen with vptr at +8: vtable entry +0x28 returns the texture bank, +0x100 lays out, +0x108 sets
// a help text (string, id), +0x110 redraws, +0x158 / +0x40 other updates.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
#define S_CALL(o, d) VFN(void, (char*), o, 8, d)(VTHIS(o, 8, d))
#define S_BANK(o) VFN(char*, (char*), o, 8, 0x28)(VTHIS(o, 8, 0x28))
#define S_TEXT(o, t, id) VFN(void, (char*, const char*, int), o, 8, 0x108)(VTHIS(o, 8, 0x108), t, id)

// A selectable item: the "locked" text unless the name is unlocked or everything is unlocked.
#define LOCKED(key) (!fn_80054FD4(lbl_80404EDC->unlocks, key) && lbl_80404EDC->unlockAll == 0)
#define ITEM(key, text, id) \
    if (LOCKED(key)) S_TEXT(p, "Locked Feature", 0x17a); else S_TEXT(p, text, id)

// ppcdiff-plain: off screen ids outside 0..13 take the default case, where the original passes an uninitialised register (t0) as the help text
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=1,0x928000c8=0,0x92034e54=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=1,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=1,0x928000c8=1,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=0,0x928000c8=0,0x92034e54=1
// Build the front-end menu screen for the current screen id (lbl_80404EDC +0xac): sets up the
// header/sprite widgets, then the per-screen item help texts (locked items show a lock text).
extern "C" void fn_8003EA88(char* p) {
    float k = 0.5f;
    lbl_80405C38 = 0;
    lbl_80405C34 = k;
    char* hdr = p + 0x10;
    float f31 = fn_802D2388() * k;
    float h = fn_802D23D4() * k;
    fn_802D3130(hdr, f31, h);
    fn_802D309C(hdr, k, k);
    fn_802D3024(hdr, k, k);
    S_CALL(p, 0x100);
    if (lbl_80404EDC->screen == 0) {
        char* base = p + 0x30000;
        fn_802D259C(base + 0x49b8);
        char* W0 = base + 0x44e4;
        fn_802D259C(base + 0x4b54);
        char* W1 = base + 0x4680;
        char* W2 = base + 0x481c;
        char* W5 = base + 0x4cf0;
        fn_802D24E4(W0, S_BANK(p), 0, 0, 1, 1);
        float wh = fn_802D4064(W0);
        float ww = fn_802D405C(W0);
        float f28 = fn_802D23D4() / wh;
        float f29 = fn_802D2388() * k / ww;
        float sw = fn_802D2388() * k;
        fn_802D3130(W0, sw, fn_802D23D4());
        fn_802D24E4(W1, S_BANK(p), 1, 0, 1, 1);
        float sw1 = fn_802D2388() * k;
        fn_802D3130(W1, sw1, fn_802D23D4());
        fn_802D3004(W1, fn_802D2388() * k, 0.0f);
        fn_802D24E4(W2, S_BANK(p), 2, 0, 1, 1);
        fn_802D31F4(W2, 0x3000);
        fn_802D309C(W2, k, k);
        float x2 = fn_802D2388() * k + 3.0f;
        fn_802D3004(W2, x2, fn_802D23D4() * k - 18.0f);
        fn_802D30C8(W2, 0.9f, 0.9f);
        fn_802D24E4(W5, S_BANK(p), 0xc, 0, 1, 1);
        fn_802D31F4(W5, 0x3000);
        fn_802D309C(W5, k, k);
        float x5 = fn_802D2388() * k + 6.0f;
        fn_802D3004(W5, x5, fn_802D23D4() * k - 30.0f);
        float w5 = fn_802D405C(W5) * f29;
        fn_802D3198(W5, w5 + w5);
        float h5 = fn_802D4064(W5) / f28;
        fn_802D31A0(W5, h5 + h5);
        if (F(S32, base, 0x4e54) == 0) fn_802D3EEC(W5, 0);
        fn_802C7000(F(GP(char), base, 0x4e54));
        fn_802C6DA8(F(GP(char), base, 0x4e54), 0.0f, 12.0f);
        fn_802C6DA8(F(GP(char), base, 0x4e54), 2.0f, 37.0f);
        fn_802C722C(F(GP(char), base, 0x4e54), 1);
        fn_802D32EC(W5, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D2A60(W0);
        fn_802D2A60(W1);
        fn_802D2A60(W2);
        fn_802D2A60(W5);
        fn_802D3DB4(W0);
        fn_802D3DB4(W1);
        fn_802D3DB4(W2);
        fn_802D3DB4(W5);
    } else {
        char* base = p + 0x30000;
        char* W0 = base + 0x44e4;
        fn_802D259C(base + 0x481c);
        char* W1 = base + 0x4680;
        fn_802D259C(base + 0x4cf0);
        char* W3 = base + 0x49b8;
        char* W4 = base + 0x4b54;
        fn_802D24E4(W0, S_BANK(p), 0xa, 0, 1, 1);
        fn_802D4064(W0);
        fn_802D405C(W0);
        fn_802D23D4();
        fn_802D2388();
        float sw = fn_802D2388() * k;
        fn_802D3130(W0, sw, fn_802D23D4());
        fn_802D24E4(W1, S_BANK(p), 0xb, 0, 1, 1);
        float sw1 = fn_802D2388() * k;
        fn_802D3130(W1, sw1, fn_802D23D4());
        fn_802D3004(W1, fn_802D2388() * k, 0.0f);
        fn_802D24E4(W3, S_BANK(p), 9, 0, 1, 1);
        fn_802D31F4(W3, 0x3000);
        fn_802D309C(W3, k, k);
        float t3 = fn_802D2388();
        float f30 = 0.61f;
        float x3 = t3 * f30;
        fn_802D3004(W3, x3, fn_802D23D4() * 0.18f);
        fn_802D30D4(W3);
        fn_802D24E4(W4, S_BANK(p), 0x12345678, 0, 1, 1);
        fn_802D31F4(W4, -1);
        fn_802D309C(W4, k, k);
        fn_802D32EC(W4, 0.1396f, 0.2336f, 0.2948f, 0.7f);
        float x4 = fn_802D2388() * f30;
        fn_802D3004(W4, x4, fn_802D23D4() * 0.17f);
        float sw4 = fn_802D2388() * 0.8f;
        fn_802D3130(W4, sw4, fn_802D23D4() * 0.12f);
        fn_802D2A60(W0);
        fn_802D2A60(W1);
        fn_802D2A60(W3);
        fn_802D2A60(W4);
        fn_802D3DB4(W0);
        fn_802D3DB4(W1);
        fn_802D3DB4(W3);
        fn_802D3DB4(W4);
    }
    lbl_803C64B4[2] = -1;
    lbl_803C64B4[3] = -1;
    char* dflt = "New Adventure";
    char* t0;           // set for screen 0 only, as in the original
    if (lbl_80404EDC->screen == 0) {
        lbl_803C64B4[7] = 0x2a;
        t0 = "Dinky Games";
    }
    switch (lbl_80404EDC->screen) {
    case 0:
    default:            // screen 0 (and anything above 0xd)
        S_TEXT(p, dflt, 0x100);
        S_TEXT(p, "Load Game", 0x101);
        S_TEXT(p, "Options", 0x10d);
        S_TEXT(p, t0, 0x15d);
        S_TEXT(p, "Extras", 0x12d);
        break;
    case 1:
        if (lbl_80404EDC->twoPlayer != 0) {
            S_TEXT(p, "One Player Game", 0x15b);
            S_TEXT(p, "Two Player Game", 0x15c);
        } else {
            S_TEXT(p, "Previews", 0x170);
            S_TEXT(p, "Tak 2 Story", 0x171);
            S_TEXT(p, "Other Cutscenes", 0x172);
            S_TEXT(p, "Art and Music", 0x173);
            S_TEXT(p, "Credits", 0x135);
        }
        break;
    case 2:
        S_TEXT(p, "The Fairly OddParents: Shadow Showdown", 0x124);
        S_TEXT(p, "Jimmy Neutron: Attack of the Twonkies", 0x125);
        S_TEXT(p, "The SpongeBob SquarePants Movie", 0x126);
        S_TEXT(p, "The SpongeBob SquarePants Home Video", 0x122);
        S_TEXT(p, "Avatar Trailer", 0x123);
        break;
    case 3:
        ITEM("XMenu_Tak2Opening", "Wake up Tak!", 0x175);
        ITEM("MeetsDJ", "The Dream Juju", 0x175);
        ITEM("tak_depart", "The Quest Begins", 0x175);
        ITEM("belly1", "I want some candy!", 0x175);
        S_TEXT(p, "More Goodies", 0x174);
        break;
    case 4:
        ITEM("belly2", "Grape\x85 creamy center", 0x175);
        ITEM("CutsBrdg", "Go easy on the Lok", 0x175);
        ITEM("MndRBol", "He's reading my mind!", 0x175);
        ITEM("MndRGiv", "I've got the three stones", 0x175);
        S_TEXT(p, "More Goodies", 0x174);
        break;
    case 5:
        ITEM("Chasm", "A long way to the bottom..", 0x175);
        ITEM("Prison", "Lok in the Box", 0x175);
        ITEM("Torment", "Party Poopers!", 0x175);
        ITEM("DJJJoins", "Ow Ow Ow", 0x175);
        S_TEXT(p, "More Goodies", 0x174);
        break;
    case 6:
        ITEM("WizOfOz", "Sleep\x85 Sleeeep", 0x175);
        ITEM("Wake", "Babbling Blockheads", 0x175);
        ITEM("PLArrive", "Power Parasites", 0x175);
        ITEM("Brother", "Can it, JB!", 0x175);
        S_TEXT(p, "More Goodies", 0x174);
        break;
    case 7:
        ITEM("Princess", "Hey you, I need some help!", 0x175);
        ITEM("Breaks", "Actually, I Stink!", 0x175);
        ITEM("MJujuInt", "Moon Juju!", 0x175);
        ITEM("Giant", "Why, hello Moe!", 0x175);
        S_TEXT(p, "More Goodies", 0x174);
        break;
    case 8:
        ITEM("Mnwhile1", "Let's party on...", 0x175);
        ITEM("Trans1", "Bear! Squirrel!", 0x175);
        ITEM("Mnwhile2", "I am the Greatest!", 0x175);
        ITEM("Trans2", "Who's the boar now?", 0x175);
        S_TEXT(p, "More Goodies", 0x174);
        break;
    case 9:
        ITEM("PNFight", "Pins is a Poopy Head!", 0x175);
        ITEM("TakLate", "Prince Lok is here!", 0x175);
        ITEM("Fluffy", "You and what army?", 0x175);
        ITEM("StilAlv1", "You did it!", 0x175);
        S_TEXT(p, "More Goodies", 0x174);
        break;
    case 10:
        ITEM("PreMonst", "But I just defeated you!", 0x175);
        ITEM("StilAlv2", "Tak's greatest fear", 0x175);
        if (LOCKED("tak2_end")) S_TEXT(p, "Locked Feature", 0x17a); else S_TEXT(p, "Is it over?", 0x175);
        break;
    case 11:
        S_TEXT(p, "Tak 1 Synopsis", 0x176);
        ITEM("XMenu_Tak1Intro", "Tak 1 Intro", 0x176);
        ITEM("XMenu_Tak1GameCinematic", "Tak 1 Resurrections Revenge", 0x176);
        if (LOCKED("XMenu_Commercials")) S_TEXT(p, "Locked Feature", 0x17a); else S_TEXT(p, "Tak 2 E3 Commercial", 0x176);
        break;
    case 12:
        if (LOCKED("XMenu_Commercials")) {
            S_TEXT(p, "Locked Feature", 0x17a);
            S_TEXT(p, "Locked Feature", 0x17a);
            S_TEXT(p, "Locked Feature", 0x17a);
            S_TEXT(p, "Locked Feature", 0x17a);
        } else {
            S_TEXT(p, "Tak2 Commercial2?\?\?", 0x176);
            S_TEXT(p, "Tak2 Commercial3?\?\?", 0x176);
            S_TEXT(p, "Tak2 Commercial4?\?\?", 0x176);
            S_TEXT(p, "Tak2 Commercial5?\?\?", 0x176);
        }
        break;
    case 13:
        ITEM("XMenu_ConceptArt", "Concept Artwork", 0x12e);
        ITEM("XMenu_TakSuitPics", "Suit Pictures", 0x17b);
        ITEM("XMenu_Music", "Tak 2 Music", 0x177);
        ITEM("XMenu_SFX1", "Tak 2 Sound Effects 1", 0x178);
        if (LOCKED("XMenu_SFX2")) S_TEXT(p, "Locked Feature", 0x17a); else S_TEXT(p, "Tak 2 Sound Effects 2", 0x179);
        break;
    }
    S_CALL(p, 0x158);
    S_CALL(p, 0x40);
    F(S32, p, 0xc) = 3;
    void* sprite = fn_80273AA0("shell\\gadgets.dbl", 0, 0);
    fn_802D2620(p + 0x1b8);
    fn_802D24E4(p + 0x1b8, S_BANK(p), 0x12345678, 0, 1, 1);
    fn_802D3130(p + 0x1b8, fn_802D2388(), 100.0f);
    fn_802D309C(p + 0x1b8, 0.5f, 0.5f);
    float x6 = fn_802D2388() * 0.5f;
    fn_802D3004(p + 0x1b8, x6, fn_802D23D4() - 50.0f);
    fn_802D32EC(p + 0x1b8, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802C8A1C(p + 0x1b8, 0, "Move", sprite, 0x12);
    fn_802C8A1C(p + 0x1b8, 1, "Select", sprite, 0x17);
    if (lbl_80404EDC->screen == 0) {
        fn_802C8A14(p + 0x1b8, 0);
        fn_802C8E28(p + 0x1b8, 0, -60.0f, 0.0f);
        fn_802C8E28(p + 0x1b8, 1, 60.0f, 0.0f);
    } else {
        fn_802C8A1C(p + 0x1b8, 2, "Cancel", sprite, 0x18);
        fn_802C8A14(p + 0x1b8, 1);
        for (int i = 0; i <= 2; i++) {
            float a = fn_802D2388() * ((float)i * 0.35f + 0.1f);
            if (i == 0) fn_802C8E28(p + 0x1b8, 0, a, 26.0f);
            else fn_802C8E28(p + 0x1b8, i, a, 20.0f);
        }
    }
    fn_802C8BDC(p + 0x1b8, 32.0f, -4.0f, 0.5f);
    fn_802C8E6C(p + 0x1b8, 0, 0.8f, 0.8f);
    fn_802C8C60(p + 0x1b8, 0, 40.0f, -4.0f, 0.5f);
    S_CALL(p, 0x110);
}

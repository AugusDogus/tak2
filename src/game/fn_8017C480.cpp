#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern F32 lbl_803661D0[];
extern GP(char) lbl_80404F64;               // game globals
extern F32 lbl_803D5278[];                    // frame time
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_80066AC8(char*, int);
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)

// Move *p toward z by d without overshooting.
static inline void Approach(F32* p, float z, float d) {
    float v = *p;
    if (v > z) {
        v = v - d;
        *p = v;
        if (v < z) *p = z;
    } else if (v < z) {
        v = v + d;
        *p = v;
        if (v > z) *p = z;
    }
}

// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106370=0x3c23d70a,0x803D5278=0x3d088889,0x92100030=0x92200000,0x92200060=0,0x92200064=0x93000060
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106370=0x40000000,0x803D5278=0x3d088889,0x92100030=0x92200000,0x92200060=0,0x92200064=0x93000060
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106370=0x00000000,0x803D5278=0x3d088889,0x92100030=0x92200000,0x92200060=0,0x92200064=0x93000060
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106370=0xbf800000,0x803D5278=0x3d088889,0x92100030=0x92200000,0x92200060=0,0x92200064=0x93000060
// Countdown of the body (+0x6370): when it runs out, clear the stun (vtable +0x30, entry 0x60), notify the game
// (fn_80066AC8) and start move 0x6700.
// ppcdiff-coverage: the 7 uncovered instructions are the v < z branch of Approach, dead here (the caller only enters when v > z)
extern "C" void fn_8017C480(char* o) {
    if (F(F32, F(GP(char), o, 0), 0x6370) > lbl_803661D0[0]) {
        Approach(&F(F32, F(GP(char), o, 0), 0x6370), lbl_803661D0[0], lbl_803D5278[0]);
        char* b = F(GP(char), o, 0);
        if (F(F32, b, 0x6370) == lbl_803661D0[0]) {
            VFN(void, (char*, int), b, 0x30, 0x60)(VTHIS(b, 0x30, 0x60), 0);
            fn_80066AC8(lbl_80404F64, 1);
            fn_801187FC(F(GP(char), o, 0), 0x6700, 1, 1, 0, 1);
        }
    }
}

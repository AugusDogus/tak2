// ppcdiff-coverage: the 7 uncovered instructions are the v < z branch of Approach, dead here (the caller only enters when v > z)
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
extern "C" {
extern F32 lbl_803D5278[];                    // frame time
struct Body;
int fn_801187FC(Body*, int, int, int, int, int);   // start a move
void fn_8010F108(Body*, int);
}
// Move p toward z by d without overshooting.
static inline void Approach(F32& p, float z, float d) {
    if (p > z) {
        p -= d;
        if (p < z) p = z;
    } else if (p < z) {
        p += d;
        if (p > z) p = z;
    }
}
struct Body {
    char pad0[0x30];
    GP(char) vt;
    char pad34[0x1f0];
    F32 timer;       // +0x224
    char pad228[0x6148];
    F32 stun;        // +0x6370
};
struct State { GP(Body) body; };
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106370=0x3c23d70a,0x803D5278=0x3d088889,0x92100030=0x92200000,0x92200060=0,0x92200064=0x93000060
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106370=0x40000000,0x803D5278=0x3d088889,0x92100030=0x92200000,0x92200060=0,0x92200064=0x93000060
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106370=0x00000000,0x803D5278=0x3d088889,0x92100030=0x92200000,0x92200060=0,0x92200064=0x93000060
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106370=0xbf800000,0x803D5278=0x3d088889,0x92100030=0x92200000,0x92200060=0,0x92200064=0x93000060
// Stun countdown of the body (+0x6370): when it runs out, clear the stun, start move 0x3700 and reset the body's timer;
// then refresh the body.
extern "C" void fn_80169580(State* o) {
    if (o->body->stun > 0.0f) {
        Approach(o->body->stun, 0.0f, lbl_803D5278[0]);
        if (o->body->stun == 0.0f) {
            Body* b = o->body;
            VFN(void, (char*, int), b, 0x30, 0x60)(VTHIS(b, 0x30, 0x60), 0);
            fn_801187FC(o->body, 0x3700, 1, 1, 0, 1);
            o->body->timer = 3.0f;
        }
        fn_8010F108(o->body, 1);
    }
}

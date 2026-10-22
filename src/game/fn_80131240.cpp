// ppcdiff-coverage: 60/67; the 7 uncovered instructions are the v < z branch of Approach, dead here (the caller only enters when v > z)
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern F32 lbl_8036166C[], lbl_80361670[];
extern F32 lbl_803D5278[];                    // frame time
void fn_801187FC(char*, int, int, int, int, int);   // start a move
extern char lbl_803D5340[];                   // message dispatcher
void fn_801CA8D4(char*, int, char*, char*);   // post message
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
// Stun countdown of the body (+0x6370): when it runs out, clear the stun (vtable +0x30, entry 0x60), post message 0xa00a2
// about the body's holder (+0x60fc), start move 0x3700 and reset the body's timer (+0x224).
extern "C" void fn_80131240(char* o) {
    if (F(F32, F(GP(char), o, 0), 0x6370) > lbl_8036166C[0]) {
        Approach(&F(F32, F(GP(char), o, 0), 0x6370), lbl_8036166C[0], lbl_803D5278[0]);
        char* b = F(GP(char), o, 0);
        if (F(F32, b, 0x6370) == lbl_8036166C[0]) {
            char* who = F(GP(char), b, 0x60fc);
            VFN(void, (char*, int), b, 0x30, 0x60)(VTHIS(b, 0x30, 0x60), 0);
            fn_801CA8D4(lbl_803D5340, 0xa00a2, who, F(GP(char), o, 0));
            fn_801187FC(F(GP(char), o, 0), 0x3700, 1, 1, 0, 1);
            F(F32, F(GP(char), o, 0), 0x224) = lbl_80361670[0];
        }
    }
}

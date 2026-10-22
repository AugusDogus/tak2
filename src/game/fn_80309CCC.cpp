#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern F32 lbl_8038B888[], lbl_8038B88C[];
void fn_80309E04(char*, char* M);   // M (r4) passes through untouched (retlive --args 2026-10-07)
}

// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x3f800000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3f000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x3f800000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3fc00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x00000000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x40200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x00000000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x00000000,0x92000064=0x00000000,0x92000068=0x40400000,0x92000074=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x00000000,0x92000064=0x00000000,0x92000068=0x40400000,0x92000074=0x40600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=1,0x92000060=0x3f800000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3f000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0xbf800000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3f000000
// Envelope step (attack +0x60, hold +0x64, decay +0x68, phase time +0x74, age +0x78, level +0x7c, +0xa0 looping):
// consume the finished attack/hold phase, set the level, update; 0 once the decay is over.
extern "C" int fn_80309CCC(char* p, float dt, char* M) {
    float t = F(F32, p, 0x74) + dt;
    F(F32, p, 0x74) = t;
    F(F32, p, 0x78) = F(F32, p, 0x78) + dt;
    if (F(S32, p, 0xa0) == 0) {
        float a = F(F32, p, 0x60);
        if (t > a && a > lbl_8038B888[0]) {
            F(F32, p, 0x60) = lbl_8038B888[0];
            F(F32, p, 0x74) = t - a;
        } else if (F(F32, p, 0x60) == lbl_8038B888[0]) {
            float u = F(F32, p, 0x74);
            float h = F(F32, p, 0x64);
            if (u > h && h > lbl_8038B888[0]) {
                F(F32, p, 0x64) = lbl_8038B888[0];
                F(F32, p, 0x74) = u - h;
            }
        }
        if (F(F32, p, 0x60) > lbl_8038B888[0]) {
            F(F32, p, 0x7c) = lbl_8038B88C[0] - (F(F32, p, 0x60) - F(F32, p, 0x74)) / F(F32, p, 0x60);
        } else if (F(F32, p, 0x64) > lbl_8038B888[0]) {
            F(F32, p, 0x7c) = lbl_8038B88C[0];
        } else {
            F(F32, p, 0x7c) = (F(F32, p, 0x68) - F(F32, p, 0x74)) / F(F32, p, 0x68);
            if (F(F32, p, 0x74) > F(F32, p, 0x68)) return 0;
        }
    }
    fn_80309E04(p, M);
    return 1;
}

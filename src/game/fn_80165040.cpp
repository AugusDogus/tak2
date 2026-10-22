// ppcdiff-run: --sane PPC_POKE=a2+0=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a2+0=0,a3+0=0x3f000000,a4+0=0xbf000000
// ppcdiff-run: --sane PPC_POKE=a2+0=0,a3+0=0x3f000000,a4+0=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a2+0=0,a3+0=0,a1+0x4f4=5,a5+0=0x3f000000,a5+4=0xbf800000,a5+8=0x3f800000,a5+0xc=0,a5+0x10=0x3f400000,0x803D527C=0x41200000,a1+0x1f4=0x41200000,a1+0x1f8=0x41200000,a1+0x1fc=0x41200000,a1+0x200=0x41200000,a1+0x204=0x41200000 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a2+0=0,a3+0=0,a1+0x4f4=2,a5+0=0x3f000000,a5+4=0x3f800000,a5+0xfc=0x3f400000,0x803D527C=0x41200000,a1+0x1f4=0x41200000,a1+0x1f8=0x41200000,a1+0x2f0=0x40000000
// ppcdiff-run: --sane PPC_POKE=a2+0=0,a3+0=0,a1+0x4f4=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x4f4=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
extern float lbl_803D527C[];             // game time
extern F32 lbl_80405140;                 // flick decay time
void* memset(void*, int, unsigned);
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Stick flick of a float-ride axis (s: history cursor +0x4f4, 64 time stamps at +0x1f4): while the stick is
// deflected the flick value is cleared. Once it is released, the strongest same-signed deflection of the last
// 0.5 s is taken from the 64-entry history (stopping at a sign change) as the flick, with a decay rate of
// -value / lbl_80405140. The flick then replaces the input and decays each frame until it crosses zero, when it
// and the history are cleared.
extern "C" void fn_80165040(char* s, F32* input, F32* value, F32* rate, F32* hist)
{
    if (!OLt(Fabs(*input), 0.0001f)) {
        *value = 0.0f;
        return;
    }
    if (*value == 0.0f) {
        S32 i = F(S32, s, 0x4f4) - 1;
        float now = lbl_803D527C[0];
        for (;;) {
            i--;
            if (i < 0) i = 0x3f;
            float v = hist[i];
            if (!OLt(Fabs(v), 0.0001f)) {
                if (*value == 0.0f) {
                    *value = v;
                } else if (!OGe(v * *value, 0.0f)) {
                    i = F(S32, s, 0x4f4);
                } else if (!OLe(Fabs(v), Fabs(*value))) {
                    *value = v;
                }
            }
            if (i == F(S32, s, 0x4f4)) break;
            if (!OLe(now - F(F32, s, 0x1f4 + i * 4), 0.5f)) break;
        }
        *rate = -*value / lbl_80405140;
    }
    *input = *value;
    if (*value != 0.0f) {
        float nv = *rate * lbl_803D5278 + *value;
        *value = nv;
        if (!OLt(nv * *rate, 0.0f)) {
            *value = 0.0f;
            memset(hist, 0, 0x100);
        }
    }
}

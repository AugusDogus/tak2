// ppcdiff-run: --sane PPC_POKE=a1+0x17c=1,a1+0x184=1
// ppcdiff-run: --sane PPC_POKE=a1+0x17c=1,a1+0x184=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x17c=1,a1+0x184=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x17c=0,a1+0x184=0
// ppcdiff-run: --sane PPC_POKE=a1+0x17c=1,a1+0x184=1 PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200017c=1,0x92000184=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92000180=0x3f800000,0x92200030=0x40000000,0x92000188=0x40400000,0x92200034=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200017c=1,0x92000184=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92000180=0x40400000,0x92200030=0x40000000,0x92000188=0x3f800000,0x92200034=0x40000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void fn_801681B0(char* p, float dt);
void fn_80169998(char*);
void fn_80169BB0(char*);
}
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
// One timed push of the handle's vector +0x118 by (0, -amount, 0) * 0.03333 / dt.
static inline void Push(char* h, float amount, float dt)
{
    volatile float zero = 0.0f;
    float inv = 1.0f / dt;
    float y = -amount;
    float x = zero;
    y = y * 0.033330000936985016f;
    x = x * 0.033330000936985016f;
    float nx = F(F32, h, 0x118) + x * inv, ny = F(F32, h, 0x11c) + y * inv;
    U32 z = F(U32, h, 0x120);
    F(F32, h, 0x118) = nx;
    F(volatile U32, h, 0x120) = z;      // the original rewrites z unchanged
    F(F32, h, 0x11c) = ny;
}
// Frame step of a ride state (s; handle +0xf0, tuning handle +0x34c) before the common update: for each of the two
// timed effects (+0x17c with clock +0x180, +0x184 with clock +0x188), once its clock has reached the tuning's
// limit (+0x30 / +0x34) the effect is ended (fn_80169998 / fn_80169BB0), else the handle is pushed down by the
// tuning's amount (+0x40 / +0x44). Skipped for a zero time step.
extern "C" void fn_8016A59C(char* s, float dt)
{
    if (!OLt(Fabs(dt), 1e-07f)) {
        if (F(S32, s, 0x17c) != 0) {
            char* h = F(GP(char), s, 0xf0);
            char* tu = F(GP(char), h, 0x34c);
            if (!OLt(F(F32, s, 0x180), F(F32, tu, 0x30))) fn_80169998(s);
            else Push(h, F(F32, tu, 0x40), dt);
        }
        if (F(S32, s, 0x184) != 0) {
            char* h = F(GP(char), s, 0xf0);
            char* tu = F(GP(char), h, 0x34c);
            if (!OLt(F(F32, s, 0x188), F(F32, tu, 0x34))) fn_80169BB0(s);
            else Push(h, F(F32, tu, 0x44), dt);
        }
    }
    fn_801681B0(s, dt);
}

// ppcdiff_c: vsret=3
// ppcdiff-run: --sane PPC_POKE=a1+0xa5c=1,a1+0xa60=1
// ppcdiff-run: --sane PPC_POKE=a1+0xa5c=1,a1+0xa60=0
// ppcdiff-run: --sane PPC_POKE=a1+0xa5c=2
// ppcdiff-run: --sane PPC_POKE=a1+0xa5c=0
// ppcdiff-run: --sane PPC_POKE=a1+0xa5c=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xa5c=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
Vec3f fn_80171310(char* p, int);                 // velocity (returned by value)
void fn_801727E0(char* o, float dt);             // airborne phase, launched
void fn_8017343C(char* s, float dt);             // airborne phase, falling
void fn_80173874(char* p, float dt);             // landing phase
}
// Per-frame update of a thrown/flying object: stores the current velocity in the owner (+0x64), runs the phase
// (+0xa5c: 1 airborne with the +0xa60 launched flag, 2 landing, 0 free: integrate the owner's position), then
// advances the owner's spin (+0x36c) by the spin rate (+0x9a0).
struct Phase { S32 state, launched; };
extern "C" void fn_80174AEC(char* c, float dt)
{
    char* o = F(GP(char), c, 0);
    F(Vec3f, o, 0x64) = fn_80171310(c, 0);
    Phase* ph = (Phase*)(c + 0xa5c);
    if (F(S32, c, 0xa5c) == 1) {
        if (ph->launched != 0) fn_801727E0(c, dt);
        else fn_8017343C(c, dt);
    }
    if (F(S32, c, 0xa5c) == 2) {
        fn_80173874(c, dt);
    } else if (F(S32, c, 0xa5c) == 0) {
        char* ow = F(GP(char), c, 0);
        F(Vec3f, ow, 0x34) += F(Vec3f, ow, 0x64) * dt;
    }
    F(F32, F(GP(char), c, 0), 0x36c) += F(F32, c, 0x9a0) * dt;
}

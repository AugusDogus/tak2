// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0,a1+0x5dc=0x40000000,a1+0x5ec=0,a1+0x4c4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0x40400000,a1+0x5dc=0x40000000,a1+0x5ec=0,a1+0x4c4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0x41200000,a1+0x5dc=0x40000000,a1+0x5ec=0,a1+0x4c4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0x41200000,a1+0x5dc=0x40000000,a1+0x5ec=1,a1+0x4c4=0x42c80000
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0,a1+0x5dc=0x40000000,a1+0x5ec=0,a1+0x4c4=0x42c80000
// ppcdiff-run: --sane PPC_ARGS=f1=-0.016 PPC_POKE=a1+0x5e0=0x40400000,a1+0x5dc=0x40000000,a1+0x5ec=1,a1+0x4c4=0x42c80000,a1+0x51c=0x80000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void fn_800DB1B8(char*, float);          // group step
void fn_8023AF58(void*, float);          // fade out over a time
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Per-frame update of a creature swarm (s) over dt: its age (+0x5e0) passes the lifetime (+0x5dc) -> it sinks
// (velocity +0x51c gets -0.03333 / dt on y each frame) and after 4 more seconds fades out (0.1 s, once, +0x5ec).
// Until then the group (+0x40c) is stepped; a group value above 40 (+0x4c4) also starts the fade.
extern "C" void fn_800DF510(char* s, float dt)
{
    if (!OLt(Fabs(dt), 1e-7f)) {
        float t = F(F32, s, 0x5e0) + dt;
        float life = F(F32, s, 0x5dc);
        F(F32, s, 0x5e0) = t;
        if (!OLt(t, life)) {
            if (!OLt(t, life + 4.0f)) {
                if (F(S32, s, 0x5ec) == 0) {
                    fn_8023AF58(s, 0.1f);
                    F(S32, s, 0x5ec) = 1;
                }
            } else {
                volatile float zero = 0.0f;          // the original scales a stored (0, -1, 0)
                float inv = 1.0f / dt;
                float dx = zero * 0.03333f * inv;
                float dy = -1.0f * 0.03333f * inv;
                F(F32, s, 0x51c) = F(F32, s, 0x51c) + dx;
                F(F32, s, 0x520) = F(F32, s, 0x520) + dy;
                F(volatile F32, s, 0x524) = F(F32, s, 0x524);
            }
        }
    }
    if (F(S32, s, 0x5ec) == 0) fn_800DB1B8(s + 0x40c, dt);
    if (!OLe(F(F32, s, 0x4c4), 40.0f) && F(S32, s, 0x5ec) == 0) {
        fn_8023AF58(s, 0.1f);
        F(S32, s, 0x5ec) = 1;
    }
}

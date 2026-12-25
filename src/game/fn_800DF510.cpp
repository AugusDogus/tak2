// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0,a1+0x5dc=0x40000000,a1+0x5ec=0,a1+0x4c4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0x40400000,a1+0x5dc=0x40000000,a1+0x5ec=0,a1+0x4c4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0x41200000,a1+0x5dc=0x40000000,a1+0x5ec=0,a1+0x4c4=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0x41200000,a1+0x5dc=0x40000000,a1+0x5ec=1,a1+0x4c4=0x42c80000
// ppcdiff-run: --sane PPC_ARGS=f1=0.016 PPC_POKE=a1+0x5e0=0,a1+0x5dc=0x40000000,a1+0x5ec=0,a1+0x4c4=0x42c80000
// ppcdiff-run: --sane PPC_ARGS=f1=-0.016 PPC_POKE=a1+0x5e0=0x40400000,a1+0x5dc=0x40000000,a1+0x5ec=1,a1+0x4c4=0x42c80000,a1+0x51c=0x80000000
#include "port/types.h"
#include "math/vec.h"
struct Swarm;
extern "C" {
void fn_800DB1B8(void*, float);           // group step
void fn_8023AF58(Swarm*, float);          // fade out over a time
}
struct Group {
    char p0[0xb8];
    F32 fb8;              // 0xb8
    char pbc[0x110 - 0xbc];
    Vec3f vel;            // 0x110
    float Fb8() const { return fb8; }
    // Impulse v (per 1/30 s) spread over a frame of dt seconds.
    void AddImpulse(const Vec3f& v, float dt) { vel += v * 0.03333f * (1.0f / dt); }
};
struct Swarm {
    char p0[0x40c];
    Group group;          // 0x40c
    char p528[0x5dc - 0x528];
    F32 life;             // 0x5dc
    F32 age;              // 0x5e0
    char p5e4[0x5ec - 0x5e4];
    S32 fading;           // 0x5ec
    void FadeOut() { if (!fading) { fn_8023AF58(this, 0.1f); fading = 1; } }
};
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Per-frame update of a creature swarm (s) over dt: its age (+0x5e0) passes the lifetime (+0x5dc) -> it sinks
// (velocity +0x51c gets -0.03333 / dt on y each frame) and after 4 more seconds fades out (0.1 s, once, +0x5ec).
// Until then the group (+0x40c) is stepped; a group value above 40 (+0x4c4) also starts the fade.
extern "C" void fn_800DF510(Swarm* s, float dt)
{
    if (!(Fabs(dt) < 1e-7f)) {
        s->age += dt;
        if (!(s->age < s->life)) {
            if (!(s->age < s->life + 4.0f)) {
                s->FadeOut();
            } else {
                s->group.AddImpulse(Vec3f(0.0f, -1.0f, 0.0f), dt);
            }
        }
    }
    if (!s->fading) fn_800DB1B8(&s->group, dt);
    if (s->group.Fb8() > 40.0f) s->FadeOut();
}

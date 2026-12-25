// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=0x1a,a1+0x8dc=0,a1+0x8e0=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=0x1a,a1+0x8dc=7,a1+0x8e0=0
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Target { char pad0[0x21c]; F32 m21c; };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x14]; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;    // +0x64
    char pad70[0x10]; GP(Model) model;
    char pad84[0x24c - 0x84]; S32 m24c;
    char pad250[0x410 - 0x250]; S32 m410;
    char pad414[0x4b0 - 0x414]; S32 m4b0;
    char pad4b4[0x4f0 - 0x4b4]; S32 gravityOff;   // +0x4f0
    char pad4f4[0x534 - 0x4f4]; F32 m534;
    char pad538[0x77c - 0x538]; S32 hold;  // +0x77c
    char pad780[0x824 - 0x780]; S32 stance;
    char pad828[8]; F32 health; F32 m834, giveUp, m83c, far;  // +0x830
    char pad844[0x850 - 0x844]; F32 reach; // +0x850
    char pad854[0x868 - 0x854]; S32 m868;
    char pad86c[0x890 - 0x86c]; F32 respawn;
    char pad894[0x8dc - 0x894]; GP(void) effect;   // +0x8dc
    char pad8e0[8]; S32 sound1, sound2;    // +0x8e8
    char pad8f0[0x908 - 0x8f0]; GP(Target) target;
    Vec3f goal;                            // +0x90c
    F32 dist;                              // +0x918
    F32 yaw, turn;                         // +0x91c
    char pad924[4]; S32 state, prevState, m930, phase;   // +0x928
    char pad938[0x944 - 0x938]; S32 event; // +0x944
    char pad948[4]; S32 m94c; F32 stateTime;
    Vec3f effectPos; S32 running; F32 since, until;  // +0x954
    char pad96c[4]; S32 armed;             // +0x970
    char pad974[0x984 - 0x974]; F32 goalYaw;
    char pad988[0xa20 - 0x988]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[0xc]; char ma84[0xac4 - 0xa84]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D527C[];                              // frame time
int fn_8023B8C8(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void fn_800B65C8(Creature*, int);                       // set state
}
struct Mover { char pad[0x30]; VS1(a) VS2(b) VS8(c) virtual void Hit(int); };  // vptr at +0x30, entry 11
extern "C" {
void fn_801C0E70(S32*);
int fn_801C0C2C(const char*, const Vec3f*, float, float, int);
int fn_801C0BD0(const char*, Creature*, float, float, S32*);
int fn_801C0BFC(const char*, const Vec3f*, int);
int fn_8023B99C(Creature*, const char*);
Vec3f fn_8023BE98(Creature*, int);
Vec3f fn_8023BE1C(Creature*, int, const Vec3f&);
void fn_8023AF58(Creature*, float);
void* fn_80293088(const char*, Vec3f*, int, Vec3f*, int, int, int, int, int);
int fn_80294BF0(void*);
void fn_801E2328(Creature*, char*);
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline void Raise(Vec3f& v, float d) { v.y += d; }
// Projectile state machine (p+0x934: 0 launch, 1 fly, 3 wait, 5 burst), with a trail effect at p+0x8dc.
extern "C" void fn_800C64C8(Creature* p)
{
    Vec3f v, w;
    if (p->running) return;
    switch (p->phase) {
    case 0:
        fn_801C0E70(&p->sound1);
        v.Set(0.0f, 4.0f, -2.0f);
        v = v * p->Rot();
        fn_8023B8C8(p, 0x300, 1, 0, 0);
        fn_801C0C2C("happy_hit", &p->Pos(), 1.0f, 0.0f, 0);
        fn_801C0C2C("happy_hit_voice", &p->Pos(), 1.0f, 0.0f, 0);
        fn_801C0BD0("happy_spinning_loop", p, 1.0f, 0.0f, &p->sound1);
        p->until = lbl_803D527C[0] + 2.0f;
        if (p->prevState == 0x1a) {
            if (p->effect) {
                fn_80294BF0(p->effect);
                p->effect = 0;
            }
            p->effectPos = fn_8023BE98(p, fn_8023B99C(p, "head"));
            p->until += 2.0f;
            Zero(w);
            SetY(w, 2.0f);
            SetZ(w, 1.0f);
            p->effect = fn_80293088("BurningHappy", &p->effectPos, 0, &w, 0, 0, 0, 0, -1);
            v = p->Pos() - p->goal;
            Raise(v, 1.0f);
            v.Normalize();
            v *= 6.0f;
            p->m534 = -1.5f;
            p->m4b0 = 0;
        }
        p->SetVel(v);
        fn_800B6808(p, 1);
        break;
    case 1:
        if (p->effect) {
            Zero(w);
            SetZ(w, 0.1f);
            w = w * p->Rot();
            p->effectPos = fn_8023BE1C(p, fn_8023B99C(p, "head"), w);
        }
        if (!(lbl_803D527C[0] <= p->until)) {
            p->m94c = 0;
            fn_800B6808(p, 5);
        }
        break;
    case 5:
        if (p->effect) {
            fn_80294BF0(p->effect);
            p->effect = 0;
        }
        fn_801C0E70(&p->sound1);
        v = p->Pos();
        if (p->m410) {
            p->m868 = 1;
            fn_801E2328(p, p->ma84);
            ((Mover*)(void*)p)->Hit(1);
            p->until = lbl_803D527C[0] + p->respawn;
            fn_800B6808(p, 3);
        } else {
            fn_8023AF58(p, 0.0f);
        }
        fn_801C0BFC("happy_explode", &p->Pos(), 0);
        fn_8028D774("GunkieDie", &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        break;
    case 3:
        if (!(lbl_803D527C[0] <= p->until)) fn_800B65C8(p, 1);
        break;
    }
}

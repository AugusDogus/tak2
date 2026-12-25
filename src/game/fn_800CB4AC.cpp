// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=0 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1301,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=1 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1301,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=0 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1302,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=1 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1302,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=0 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1300,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_800D4CD4=1 PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x80=0x92600000,0x926000f0=0x92610000,0x92610008=0x1300,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0,a1+0x978=0x40000000,a1+0x97c=0x3f800000,a1+0x980=0x40400000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct Avatar { char pad0[0x1b8]; S32 mode; };
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x5bf8 - 0x40]; GP(Avatar) avatar; };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;    // +0x64
    char pad70[0x10]; GP(Model) model;
    char pad84[0x24c - 0x84]; S32 m24c;
    char pad250[0x410 - 0x250]; S32 m410;
    char pad414[0x4b0 - 0x414]; S32 m4b0;
    char pad4b4[0x4f0 - 0x4b4]; S32 gravityOff;   // +0x4f0
    char pad4f4[0x500 - 0x4f4]; S32 m500; char pad504[0x534 - 0x504]; F32 m534;
    S32 chargeHit; char pad53c[0x77c - 0x53c]; S32 hold;  // +0x77c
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
    F32 charge; S32 m94c; F32 stateTime;
    Vec3f effectPos; S32 running; F32 since, until;  // +0x954
    char pad96c[4]; S32 armed;             // +0x970
    char pad974[4]; Vec3f spot; F32 goalYaw;  // +0x978
    char pad988[8]; GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[0xa90 - 0xa78]; Vec3f home;  // +0xa90
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
struct Clock { char pad[0x20]; F32 time; };
extern "C" {
extern const F32 lbl_80406F6C;                          // 2 pi
extern S32 lbl_80405F88;                                // random generator state
extern Clock lbl_803D525C;                              // game clock
float fn_8018D424(float);                               // sinf
float fn_8018D25C(float);                               // cosf
float fn_801CDFCC(S32* seed, float lo, float hi);       // random float in [lo, hi]
unsigned fn_802AFFB4(char*);                            // animation progress
void fn_800B6A34(Creature*, int);
int fn_800939CC(Creature*, int);
void fn_80093A50(Creature*, Vec3f*, int, float);
int fn_800D4CD4(Creature*, Vec3f*);
void fn_800B65C8(Creature*, int);                       // set state
void fn_800B6808(Creature*, int);                       // set action
void fn_801E8AE8(Creature*, float);
int fn_8023B8C8(Creature*, int, int, int, int);         // play animation
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline void SetRotY(Mtx33& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
// Spawner/attack state machine (+0x934: 0 init, 1 spray of effects, 3 move to the marker, 5 finish).
extern "C" void fn_800CB4AC(Creature* p)
{
    Vec3f v;
    if (p->running) return;
    switch (p->phase) {
    case 0:
        p->moveOn = 0;
        fn_801E8AE8(p, 0.0f);
        if (p->target->avatar->mode != 0xc) fn_800B6A34(p, 2);
        fn_8023B8C8(p, 0x400, 1, 0, 0);
        fn_800B6808(p, 1);
        p->event = 0;
        p->hold = 0;
        p->until = 0.0f;
        p->running = 1;
        p->since = lbl_803D525C.time;
        break;
    case 1:
        if (fn_802AFFB4(p->model->track) <= 0x31) {
            if (!(lbl_803D525C.time <= p->until)) {
                p->turnOn = 1;
                p->aimPitch = 0.0f;
                p->aimOn = 1;
                p->aimYaw = p->yaw;
                fn_800939CC(p, 0x4b);
                float x = fn_801CDFCC(&lbl_80405F88, -0.5f, 0.5f);
                float y = fn_801CDFCC(&lbl_80405F88, -0.25f, 0.5f);
                float z = fn_801CDFCC(&lbl_80405F88, -2.0f, 0.0f);
                PORT_TEMP(Vec3f, w)(x, y + 1.0f, z);
                w = w * p->Rot();
                w = p->goal + w;
                fn_80093A50(p, &w, 0, 7.0f);
                p->until = lbl_803D525C.time + 0.15f;
                if (p->event) {
                    p->hold = 0;
                    p->event = 0;
                } else {
                    p->hold = 1;
                    p->event = 1;
                }
            }
        } else {
            p->charge += 0.4f;
            if (!(p->charge >= 0.0f)) {
                Zero(v);
                SetZ(v, 2.2f);
                Mtx33 m;
                SetRotY(m, fn_801CDFCC(&lbl_80405F88, 0.0f, lbl_80406F6C));
                v = v * m;
                p->spot = v + p->home;
                fn_8023B8C8(p, 0x1300, 0, 0, 0);
                fn_800B6808(p, 3);
                p->running = 1;
                p->since = lbl_803D525C.time;
            } else {
                p->charge = -1.0f;
                fn_800B6808(p, 5);
            }
        }
        break;
    case 3:
        p->aimYaw = p->yaw;
        p->aimOn = 1;
        p->speed = 0.0f;
        if (p->model->anim->id == 0x1301) {
            v = p->spot - p->Pos();
            SetY(v, 0.0f);
            v.Normalize();
            v *= 2.0f;
            p->vel = v;
        }
        if (p->model->anim->id == 0x1302) {
            fn_800B6808(p, 0);
        } else {
            PORT_TEMP0(Vec3f, to);
            to = p->spot;
            if (fn_800D4CD4(p, &to)) {
                Zero(v);
                p->vel = v;
                fn_800B6808(p, 0);
            }
        }
        break;
    case 5:
        p->event = 0;
        fn_800B65C8(p, 2);
        break;
    }
}

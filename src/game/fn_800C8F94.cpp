// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Obj {
    char pad0[0x28]; S32 m28; char pad2c[4];
    VS8(a) VS3(b) virtual void E11(int); VS5(c) virtual void E17(); VS2(d) virtual void E20();
};
struct Creature;
struct Minion { GP(Creature) obj; GP(Minion) next; F32 until; };
struct Creature : Obj {
    Vec3f pos;                             // +0x34
    Mtx33 rot; Vec3f vel;    // +0x64
    char pad70[0x10]; GP(Model) model;
    char pad84[0x24c - 0x84]; S32 m24c;
    char pad250[0x374 - 0x250]; S32 m374, m378; char pad37c[0x410 - 0x37c]; S32 m410;
    char pad414[0x4b0 - 0x414]; S32 m4b0;
    char pad4b4[0x4f0 - 0x4b4]; S32 gravityOff;   // +0x4f0
    char pad4f4[0x500 - 0x4f4]; S32 m500; char pad504[0x534 - 0x504]; F32 m534;
    S32 chargeHit; char pad53c[0x77c - 0x53c]; S32 hold;  // +0x77c
    char pad780[0x824 - 0x780]; S32 stance;
    char pad828[8]; F32 health; F32 m834, giveUp, m83c, far;  // +0x830
    char pad844[0x850 - 0x844]; F32 reach; // +0x850
    char pad854[0x868 - 0x854]; S32 m868;
    S32 hasHome; char pad870[0x890 - 0x870]; F32 respawn;
    char pad894[0x8dc - 0x894]; GP(void) effect;   // +0x8dc
    char pad8e0[8]; S32 sound1, sound2;    // +0x8e8
    char pad8f0[0x908 - 0x8f0]; GP(Target) target;
    Vec3f goal;                            // +0x90c
    F32 dist;                              // +0x918
    F32 yaw, turn;                         // +0x91c
    char pad924[4]; S32 state, prevState, m930, phase;   // +0x928
    char pad938[0x944 - 0x938]; S32 event; // +0x944
    F32 baseY; S32 m94c; F32 stateTime;
    Vec3f effectPos; S32 running; F32 since, until;  // +0x954
    char pad96c[4]; S32 armed;             // +0x970
    char pad974[0x984 - 0x974]; F32 goalYaw;
    char pad988[8]; GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    GP(Minion) minions; char pada7c[8]; Vec3f home;  // +0xa78
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
struct Clock { char pad[0x20]; F32 time; };
extern "C" {
extern F32 lbl_80406F68;                                // pi
extern Clock lbl_803D525C;                              // game clock
float fn_8018C24C(float, float);                        // atan2
float fn_8018D424(float);                               // sinf
float fn_8018D25C(float);                               // cosf
void fn_800B65C8(Creature*, int);                       // set state
void fn_800B6808(Creature*, int);                       // set action
void fn_800D0D48(Creature*);
void fn_800D2E30(Creature*, float);
int fn_801C0BFC(const char*, Vec3f*, int);              // sound at a position
void fn_801E8C54(Creature*, float);
void fn_8020B538(Creature*, float, float);
int fn_8023B8C8(Creature*, int, int, int, int);         // play animation
void fn_802523D0(Creature*);
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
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
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Object state machine (+0x934: 0 spawn effects by kind +0x824 (fall-through 0 -> 2 -> 1), 1 push the objects of the
// list at +0xa78 into place until the timer +0x890 runs out, 5 shut down).
extern "C" void fn_800C8F94(Creature* p)
{
    if (p->running) return;
    switch (p->phase) {
    case 0:
        if (p->hasHome) p->pos = p->home;
        p->m374 = 0;
        p->m28 = 0;
        p->m378 = 0;
        fn_801E8C54(p, 0.0f);
        switch (p->stance) {
        case 0:
            p->respawn = lbl_803D525C.time + 2.0f;
            fn_801C0BFC("grunt_respawn", &p->pos, 0);
            fn_8028D774("WoodyResSM", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_800B6808(p, 1);
        case 2:
            p->respawn = lbl_803D525C.time + 2.0f;
            fn_801C0BFC("shaman_respawn", &p->pos, 0);
            fn_8028D774("shaman_respawn", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_800B6808(p, 1);
        case 1:
            p->respawn = lbl_803D525C.time + 2.0f;
            fn_801C0BFC("warrior_respawn", &p->pos, 0);
            fn_8028D774("warrior_respawn", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_800B6808(p, 1);
            break;
        }
        break;
    case 1:
        switch (p->stance) {
        case 0:
        case 1:
        case 2:
            if (lbl_803D525C.time >= p->respawn) fn_800B6808(p, 5);
            for (Minion* n = p->minions; n; n = n->next) {
                if (!(n->obj->Pos().y >= p->Pos().y - 3.0f)) SetY(n->obj->pos, p->Pos().y);
                if (!(n->until >= lbl_803D525C.time + 1.0f)) {
                    Vec3f v;
                    v = p->pos - n->obj->pos;
                    Mtx33& rot = n->obj->rot;
                    SetRotY(rot, Yaw(v));
                    Zero(v);
                    if (!(n->until >= lbl_803D525C.time)) {
                        SetZ(v, 3.5f);
                        v.x = 9.0f;
                    } else {
                        SetZ(v, 3.5f - (n->until - lbl_803D525C.time));
                        v.x = 4.0f;
                    }
                    v = v * n->obj->Rot();
                    float dy = n->obj->pos.y - Y(p->pos);
                    if (!(dy >= 1.0f)) {
                        if (!(dy >= 1.5f)) SetY(v, 0.5f);
                        else SetY(v, 1.0f);
                    }
                    n->obj->vel = v;
                    n->obj->E20();
                    n->obj->E17();
                }
            }
            break;
        }
        break;
    case 5:
        p->E11(0);
        fn_802523D0(p);
        fn_800D2E30(p, 0.0f);
        p->health = 1.0f;
        fn_800B65C8(p, 1);
        switch (p->stance) {
        case 1:
            break;
        case 2:
            fn_800D0D48(p);
            fn_8020B538(p, 0.5f, 0.8f);
            break;
        case 0:
            fn_8020B538(p, 0.5f, 0.8f);
            fn_8023B8C8(p, 0x900, 0, 0, 0);
            fn_800D0D48(p);
            p->running = 1;
            p->since = lbl_803D525C.time;
            break;
        }
        break;
    }
}

// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x80=0x92600000,0x92600104=0,a1+0x84=0x92700000,0x92700104=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x80=0x92600000,0x92600104=1,a1+0x84=0x92700000,0x92700104=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#ifdef TAK2_HOST
#include <math.h>
#endif
struct Rot33 : Mtx33 {
    Rot33& operator=(const Rot33& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
extern "C" float fn_801B6C44(float, float, float, float);
struct Shot {
    char p0[0x3c];
    F32 gravity;                         // 0x3c
    char p40[0x50 - 0x40];
    Vec3f dir;                           // 0x50
    F32 scale;                           // 0x5c
    char p60[0xe8 - 0x60];
    Shot(const Shot& o) asm("fn_80182FF0");
    void Destroy(int) asm("fn_800805F0");
};
struct Model { char p0[0x104]; U32 flags; };
struct Ball { char p0[0x34]; Vec3f pos; Rot33 rot; };
struct Clock { char p0[0x1c]; F32 dt; char p20[0x1c]; S32 mode; float Dt() const { return dt; } };
struct Obj { char pad[0x30]; VS8(a) VS3(b) virtual void E11(int); };   // vptr +0x30
struct Catapult {
    char p0[0x34];
    Vec3f pos;                           // 0x34
    Rot33 rot;                           // 0x40
    char p64[0x80 - 0x64];
    GP(Model) model;                     // 0x80
    char p84[0x2908 - 0x84];
    char inv[0x2acc - 0x2908];           // 0x2908
    GP(char) shadow;                     // 0x2acc
    char p2ad0[0x2ae0 - 0x2ad0];
    F32 power;                           // 0x2ae0
    S32 f2ae4;
    Vec3f turn;                          // 0x2ae8
    char p2af4[0x2bbc - 0x2af4];
    GP(Ball) held;                       // 0x2bbc
    char p2bc0[0x2bcc - 0x2bc0];
    F32 fireTime;                        // 0x2bcc
    F32 wakeTime;                        // 0x2bd0
};
struct Globals { char p0[0x3dc]; GP(Ball) players[2]; U32 count; Ball* Get(unsigned i) { return i < count ? (Ball*)players[i] : 0; } };
extern "C" {
extern Vec3f lbl_803BF794;               // held item offset, set on first use
extern S32 lbl_80405BA8;                 // its guard
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees -> radians
extern Clock lbl_803D525C;
extern F32 lbl_803D5278[];
extern GP(Globals) lbl_80404F64;
extern GP(char) lbl_8040594C;
int fn_802E83C8(char*, char*);
void fn_800E6894(Catapult*);
void fn_802523D0(Catapult*);
GP(Shot)* fn_800863A8(char*, int);
float fn_8018C24C(float, float);
int fn_8023B8C8(Catapult*, int, int, int, int);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}

static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Catapult-style launcher: keeps the held item at 1.11 in front of the actor, turns toward the first player at
// 30000/s while the heading error is above 5 degrees, and when the timer (+0x2bcc) runs out searches the launch speed
// (+0x2ae0) by step-halving until the predicted range matches the distance to the player within 1.0.
extern "C" void fn_800E7190(Catapult* p)
{
    if (p->held) {
        if (!lbl_80405BA8) {
            lbl_803BF794.Set(0.0f, 0.0f, 1.11f);
            lbl_80405BA8 = 1;
        }
        const Mtx33& M = p->rot;
        const Vec3f& P = p->pos;
        p->held->pos = P + lbl_803BF794 * M;
        p->held->rot = p->rot;
    }
    if (p->fireTime == 1000.0f) return;
    if (p->wakeTime > 0.0f) {
        Clock* c = &lbl_803D525C;
        int mode = c->mode;             // clock mode as a flag, not used further
        if (mode) mode = 1;
        p->wakeTime -= c->dt;
        if (p->wakeTime > 0.0f) return;
        ((Obj*)p)->E11(0);
        if (p->shadow) fn_802E83C8(lbl_8040594C, p->shadow);
        fn_800E6894(p);
        fn_802523D0(p);
        p->fireTime = 3.0f;
    }
    Ball* pl = lbl_80404F64->Get(0);
    Vec3f fw = p->rot.Fwd();
    if ((p->model->flags & 1) == 0) {
        float h = Yaw(fw);
        float rel = WrapPi(Atan2(pl->pos.x - p->pos.x, pl->pos.z - p->pos.z) - h);
        if (fabsf(rel) > 5.0f * lbl_80406F88) {
            float k = lbl_803D525C.Dt() * 30000.0f;
            if (rel < 0.0f) k = -k;
            p->turn.Set(0.0f, k, 0.0f);
            p->fireTime += lbl_803D525C.Dt();
        }
    }
    p->fireTime -= lbl_803D5278[0];
    if (p->fireTime > 0.0f) return;
    GP(Shot)* a = fn_800863A8(p->inv, 0);
    const Vec3f& pp = pl->pos;
    const Vec3f& q = p->pos;
    float dist = (pp - q).Length();
    if (dist < 10.0f) {
        p->fireTime = 0.5f;
        return;
    }
    p->power = 1.0f;
    float step = 0.5f;
    Shot aim(**a);
    float err;
    for (;;) {
        Vec3f u = fw;
        u += aim.dir.Ref();
        u *= aim.scale;
        u *= 0.7f / p->power;
        float f = fn_801B6C44(2.8f, 0.0f, u.y, aim.gravity);
        float range = fn_8018CF54(u.x * u.x + u.z * u.z) * f;
        err = fabsf(dist - range);
        if (err > 1.0f) {
            if (range > dist) p->power += step;
            else p->power -= step;
            step *= 0.5f;
        }
        if (!(err > 1.0f)) break;
        if (fabsf(step) < 0.01f) break;
    }
    fn_8023B8C8(p, 0x300, 0, 0, 0);
    p->fireTime = 5.0f;
    aim.Destroy(2);
}

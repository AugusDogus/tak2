// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Kart;
struct View;
extern "C" {
extern const U8 lbl_80406467;            // default wheel flag
void fn_800E62BC(Kart* o);
void fn_800EA674(View*);
}
struct View {                            // one wheel
    char p0[0x34];
    F32 rest, slope, rate;               // 0x34
    char p40[4];
    U8 flag;                             // 0x44
    char p45[0x94 - 0x45];
    F32 f94, f98, len, force;            // 0x94
    char pa4[0xbc - 0xa4];
    S32 fbc, fc0, fc4, fc8;              // 0xbc
    char pcc[0x15c - 0xcc];
    S32 f15c;
    char p160[0x23c - 0x160];
    S32 f23c;
    char p240[0x24c - 0x240];
    struct { S32 v; char p4[0xc]; } hist[100];   // 0x24c, up to 0x88c
    char p88c[0x8a8 - 0x88c];
    void Reset()
    {
        f94 = 0.0f;
        f98 = 0.0f;
        f15c = 0;
        flag = lbl_80406467;
        fbc = 0;
        fc0 = 0;
        fc4 = 0;
        fc8 = 0;
        f23c = 0;
        for (int i = 0; i < 100; i++) hist[i].v = 0;
        PORT_F(S32, this, 0x880) = -1;
    }
    void SetLoad(float t)
    {
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;
        len = t * slope + rest;
        force = rate * len;
    }
};
struct Wheel { S32 f0; View view; };
struct Axle { char p0[8]; Wheel wheel[2]; };
struct Shared { char p0[0x140]; F32 f140, f144, f148, f14c, f150, f154; char p158[0x188 - 0x158]; };
struct Object {
    char p0[0x30];
    VS8(a) VS8(b) VS1(c)                 // 0x30 vptr
    virtual void V17();
    VS2(d)
    virtual void V20();
};
struct Kart : Object {
    Vec3f pos;                           // 0x34
    Mtx33 rot;                           // 0x40
    Vec3f vel, spin;                     // 0x64
    char p7c[0x408 - 0x7c];
    S32 f408, f40c;
    F32 f410, f414;
    S32 f418, f41c;
    char p420[0x438 - 0x420];
    Shared shared;                       // 0x438
    Axle axle[2];                        // 0x5c0
    char p2880[0x28c8 - 0x2880];
    Vec3f startPos;                      // 0x28c8
    Mtx33 startRot;                      // 0x28d4
    char p28f8[0x2b44 - 0x28f8];
    F32 f2b44;
    S32 f2b48;
    F32 f2b4c, f2b50;
    S32 f2b54;
    char p2b58[0x2bb8 - 0x2b58];
    S32 f2bb8;
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void Copy(Mtx33& a, const Mtx33& b)
{
    a.m[0] = b.m[0]; a.m[1] = b.m[1]; a.m[2] = b.m[2];
    a.m[3] = b.m[3]; a.m[4] = b.m[4]; a.m[5] = b.m[5];
    a.m[6] = b.m[6]; a.m[7] = b.m[7]; a.m[8] = b.m[8];
}
// Reset a vehicle-like object (o) to its start: velocities zeroed, position and orientation restored from
// +0x28c8 / +0x28d4, two refresh virtuals, the six floats at +0x578 zeroed; each of its 2 x 2 wheels (0x8ac bytes,
// first at +0x5cc, 0x1160 per pair) gets its contact state cleared (100 history slots, default flag, rest length
// +0x9c from +0x34 and force +0xa0) and is re-initialised; then fn_800E62BC and the driving state is cleared.
extern "C" void fn_800E301C(Kart* o)
{
    Zero(o->vel);
    Zero(o->spin);
    o->pos = o->startPos;
    Copy(o->rot, o->startRot);
    o->V20();
    o->V17();
    o->shared.f140 = 0.0f;
    o->shared.f144 = 0.0f;
    o->shared.f148 = 0.0f;
    o->shared.f14c = 0.0f;
    o->shared.f150 = 0.0f;
    o->shared.f154 = 0.0f;
    for (int a = 0; a <= 1; a++) {
        for (int b = 0; b <= 1; b++) {
            o->axle[a].wheel[b].view.Reset();
            o->axle[a].wheel[b].view.SetLoad(0.0f);
            fn_800EA674(&o->axle[a].wheel[b].view);
        }
    }
    fn_800E62BC(o);
    o->f41c = 0;
    o->f408 = 0;
    o->f40c = 0;
    o->f410 = 1.0f;
    o->f418 = 0;
    o->f2b44 = 0.0f;
    o->f2b48 = 0;
    o->f2b4c = 0.0f;
    o->f2b54 = 0;
    o->f414 = 1.0f;
    o->f2b50 = 0.0f;
    o->f2bb8 = 0;
}

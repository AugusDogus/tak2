// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
float fn_8018D424(float);                  // sinf
float fn_8018D25C(float);                  // cosf
extern F32 lbl_80406F88;             // degrees to radians
extern F32 lbl_80406F8C;             // radians to degrees
}
struct M4;
extern "C" int fn_8000FBA0(M4*, M4*);     // copy (out, in)
static inline void SinCos(float a, float& s, float& c)
{
    s = fn_8018D424(a);
    c = fn_8018D25C(a);
}
struct M4 {
    F32 m[4][4];
    M4() {}
    void SetRotX(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    void SetRotY(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // rotation by Euler angles: Y * (X * Z)
    void SetEuler(const Vec3f& a)
    {
        PORT_TEMP0(M4, tx);
        M4& x = tx;
        PORT_TEMP0(M4, y);
        PORT_TEMP0(M4, z);
        PORT_TEMP0(M4, t);
        x.SetRotX(a.x);
        y.SetRotY(a.y);
        z.SetRotZ(a.z);
        t.Mul(x, z);
        Mul(y, t);
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};

struct Pad {
    char p0[0x84];
    S32 boost;
    char p88[0xa4 - 0x88];
    F32 x, y;
    char pac[0xdc - 0xac];
    S32 active;
    float X() const { if (active) return x; return 0.0f; }
    float Y() const { if (active) return y; return 0.0f; }
};
// Controller manager: slot 10 returns the pad of a port.
struct PadMgr { VS8(a) VS2(b) virtual Pad* Get(int port); };
// Body of an actor (vptr at +4): slot 23 = "is airborne/held" test.
struct Body { char p0[4]; VS8(a) VS8(b) VS7(c) virtual int Test(); };
struct Target {
    char p0[0x64];
    Vec3f pos;
    char p70[0x32c - 0x70];
    S32 state;
    char p330[0x408 - 0x330];
    GP(Body) body;
    char p40c[0x5bdc - 0x40c];
    S32 f5bdc;
    char p5be0[0x60fc - 0x5be0];
    S32 port;
};
struct Level { S32 f0, id; };
struct Game {
    char p0[0x3a0];
    GP(Level) level;
    char p3a4[0x3dc - 0x3a4];
    GP(Target) player;
    char p3e0[4];
    U32 count;
    Target* Player() { Target* r = 0; if (count) r = player; return r; }
};
struct Script {
    char p0[0x4c];
    S32 flags, f50;
    int Busy() const { int r = 1; if (!f50) r = 0; return r; }
};
struct Hud { char p0[0x54a0]; GP(Script) script; };
struct Cam {
    char p0[0x10];
    GP(Target) target;
    S32 flags;
    char p18[0x64 - 0x18];
    Vec3f disp;
    char p70[0xb4 - 0x70];
    S32 fb4;
    char pb8[0xcc - 0xb8];
    F32 fcc;
    char pd0[0xdc - 0xd0];
    F32 bank, yaw, fe4;
    char pe8[0x104 - 0xe8];
    F32 f104;
    char p108[0x144 - 0x108];
    F32 f144;
    char p148[0x164 - 0x148];
    F32 f164;
    char p168[0x194 - 0x168];
    S32 step;
    char p198[0x258 - 0x198];
    S32 f258;
    int Idle() const { return !(flags & 1); }
};
extern "C" {
extern GP(PadMgr) lbl_804055C4;
extern GP(Game) lbl_80404F64;
extern GP(Hud) lbl_80404EDC;
void fn_800FC7D0(F32*);
void fn_800F63B0(Cam*, Vec3f*, float rate, float dt);
int fn_800F647C(Vec3f*, float x, float z, F32* ang);
void fn_800FED44(Cam*, float);
void fn_800FED5C(Cam*, float dt, int pull, Vec3f*, Vec3f*);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

static inline float Fabs(float x) { return (float)__builtin_fabs(x); }
static inline int IAbs(int x) { return (int)__builtin_fabs(x); }
#define kStickStep ((1.0f - 0.2f) / 20.0f)   // 20 bank steps over the stick range 0.2..1
// Stick steering of the glider/board camera rig `p`: reads the pad of the owning player (stick x/y at
// pad+0xa4/0xa8), applies the turn impulse (fn_800F63B0), quantises the stick into a bank step (p+0x194),
// eases the bank angle p+0xdc toward it (clamped to +-35 degrees, p+0xe4 = lift factor), then rotates the
// offset eye - at by heading, bearing and bank and stores the resulting displacement in p+0x64. Flag word p+0x14:
// 0x200 banking, 0x01000000/0x04000000 boost latch, 0x40 enables the follow-up move (fn_800FED5C).
extern "C" void fn_800FAB3C(Cam* p, Vec3f* at, float dt, Vec3f* eye)
{
    PORT_TEMP0(M4, rot);
    PORT_TEMP0(Vec3f, e);
    PORT_TEMP0(Vec3f, t);
    PORT_TEMP0(F32, ang);
    p->flags &= ~0x200;
    Zero(p->disp);
    if (p->target->state == 6) return;
    Pad* pad = lbl_804055C4->Get(p->target->port);
    float sx = pad->X();
    float sy = pad->Y();
    if (lbl_80404F64->level->id == 0x28 && lbl_80404F64->Player()->f5bdc) sx = sy = 0.0f;
    Script* s = lbl_80404EDC->script;
    if ((s->flags & 0x800) || s->Busy()) sx = sy = 0.0f;
    float gain;
    if (p->fb4 & 4) gain = 90.0f; else gain = 100.0f;
    PORT_TEMP(Vec3f, v)(p->target->pos);
    int ok = 1;
    fn_800FC7D0(&v.x);
    if (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f) ok = 0;
    if (!(p->f104 - p->f164 <= 1.0f)) ok = 0;
    if (p->target->body->Test()) ok = 1;
    if (!ok) sy = 0.0f;
    float mag = Fabs(sx * sx * sx);
    if (!(mag <= 1.0f)) mag = 1.0f;
    float turn = gain * mag;
    if (sx < -0.3f || (p->flags & 0x2000)) fn_800F63B0(p, at, -turn, dt);
    else if (sx > 0.3f || (p->flags & 0x4000)) fn_800F63B0(p, at, turn, dt);
    else if (v.x != 0.0f || v.z != 0.0f || (p->flags & 0xc)) fn_800F63B0(p, at, 0.0f, dt);

    int step = 0;
    t = *eye - *at;
    e.Set(0.0f, p->yaw * lbl_80406F88, 0.0f);
    rot.SetEuler(e);
    t = rot.Transform(t);
    fn_800F647C(&t, 0.0f, 0.0f, &ang);
    ang *= lbl_80406F88;
    e.Set(0.0f, -ang, 0.0f);
    rot.SetEuler(e);
    t = rot.Transform(t);

    float a = Fabs(sy);
    if (!(a < 0.2f)) {
        if (a >= 0.2f)
            do step++; while (step <= 20 && a >= (float)step * kStickStep + 0.2f);
    }
    if (step > 0x12) step = 0x19;
    if (!(sy >= 0.0f)) step = -step;
    int cur;
    for (cur = 0; cur <= 20 && Fabs(p->bank) * lbl_80406F8C >= (float)cur * 1.75f; cur++) ;
    if (!(p->bank >= 0.0f)) cur = -cur;
    int diff = step - cur;
    p->step = step;
    int n = IAbs(diff);
    if (n > 1) {
        if (!(a <= 0.2f)) {
            p->flags |= 0x200;
            float k = (float)diff * 0.07f;
            p->bank += dt * k;
        } else {
            float k = (float)n * 0.07f;
            float d = dt * k;
            if (!(Fabs(p->bank) >= d)) p->bank = 0.0f;
            else if (!(p->bank <= 0.0f)) p->bank -= d;
            else if (!(p->bank >= 0.0f)) p->bank += d;
        }
    }
    if (!(p->bank <= lbl_80406F88 * 35.0f)) p->bank = lbl_80406F88 * 35.0f;
    if (!(p->bank >= 0.0f)) {
        if (!(p->bank >= lbl_80406F88 * -35.0f)) p->bank = lbl_80406F88 * -35.0f;
        p->fe4 = p->bank / (lbl_80406F88 * -60.0f) * 1.5f;
    }
    e.Set(p->bank, 0.0f, 0.0f);
    rot.SetEuler(e);
    t = rot.Transform(t);
    e.Set(0.0f, ang, 0.0f);
    rot.SetEuler(e);
    t = rot.Transform(t);
    t += *at;
    p->disp = t - *eye;

    if (!(p->flags & 0x4000000)) p->flags &= ~0x1000000;
    if ((p->fb4 & 8) && p->target->state != 4) p->flags &= ~0x4000000;
    if (!(p->flags & 0x200)) {
        if (pad->boost || (p->flags & 0x4000000)) {
            p->flags |= 0x5000000;
            if (p->Idle()) fn_800FED44(p, 20.0f);
        }
    } else {
        if (p->Idle()) fn_800FED44(p, 20.0f);
    }
    if ((p->flags & 0x40) && IAbs(step) <= 0x18) {
        if ((p->flags & 0x1000200) || p->f258) fn_800FED5C(p, dt, 1, eye, at);
        else if (!(p->fcc <= p->f144)) fn_800FED5C(p, dt, 0, eye, at);
    } else if (!(p->fcc <= p->f144)) fn_800FED5C(p, dt, 0, eye, at);
}
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3f800000,0x913000a4=0x40000000
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0xbf000000,0x913000a4=0xbf000000,a1+0xdc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0x3f000000,a1+0x14=0x40,a1+0x258=0 PPC_ARGS=f1=0.01
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0xbf000000,a1+0x14=0x40,a1+0x258=1 PPC_ARGS=f1=0.01
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0x3f000000,a1+0x14=0x1000240 PPC_ARGS=f1=10.0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0x3f800000,a1+0x14=0x200
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0xbf800000,a1+0x14=0x201
// ppcdiff-run: PPC_VRET=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0 PPC_POKE=a1+0x14=0
// ppcdiff-run: PPC_VRET=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0 PPC_POKE=a1+0x14=4
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x80404F64=0x91400000,0x914003a0=0x91400800,0x91400804=0x28,0x914003e4=1,0x914003dc=0x91410000,0x91415bdc=1,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x80404F64=0x91400000,0x914003a0=0x91400800,0x91400804=0x28,0x914003e4=0,0x00005bdc=0,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0x3f800000,0x9231004c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0x3f800000,0x9231004c=4 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0x3f800000,0x9231004c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0x3f800000;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0x40000000,0x9231004c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0xc0000000,0x9231004c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0

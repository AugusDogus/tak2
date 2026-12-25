#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Quat;
struct M4;
struct M33;
extern "C" {
extern F32 lbl_80406F68;                 // pi
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
float fn_8018C24C(float, float);         // atan2f
void fn_8020FA64(const Quat*, M4*);      // quaternion -> matrix
int fn_8020D0D8(M33*, Vec3f*);           // matrix -> Euler angles
void fn_8020F814(M4*, Quat*);            // matrix -> quaternion
}
struct M4 {
    F32 m[4][4];
    M4() {}
    M4(const M33& a);
};
struct M33 : Mtx33 {
    M33() {}
    M33(const M33& b) { *(Mtx33*)this = b; }
    void Set(const M4& a)
    {
        m[0] = a.m[0][0]; m[1] = a.m[0][1]; m[2] = a.m[0][2];
        m[3] = a.m[1][0]; m[4] = a.m[1][1]; m[5] = a.m[1][2];
        m[6] = a.m[2][0]; m[7] = a.m[2][1]; m[8] = a.m[2][2];
    }
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    // *this = *this * r
    void Mul(const M33& r)
    {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
    M33& Ref() { return *this; }   // writes the rotation through a pointer, as the original does
    void RotateY(float a)
    {
        M33 t;
        t.Ref().SetRotY(a);
        Mul(t);
    }
    void RotateZ(float a)
    {
        M33 t;
        t.Ref().SetRotZ(a);
        Mul(t);
    }
    void SetEuler(const Vec3f& a)
    {
        SetRotX(a.x);
        RotateZ(a.z);
        RotateY(a.y);
    }
    // *this times the transpose of b
    M33 MulT(const M33& b) const
    {
        M33 t;
        t.m[0] = m[0] * b.m[0] + m[1] * b.m[1] + m[2] * b.m[2];
        t.m[1] = m[0] * b.m[3] + m[1] * b.m[4] + m[2] * b.m[5];
        t.m[2] = m[0] * b.m[6] + m[1] * b.m[7] + m[2] * b.m[8];
        t.m[3] = m[3] * b.m[0] + m[4] * b.m[1] + m[5] * b.m[2];
        t.m[4] = m[3] * b.m[3] + m[4] * b.m[4] + m[5] * b.m[5];
        t.m[5] = m[3] * b.m[6] + m[4] * b.m[7] + m[5] * b.m[8];
        t.m[6] = m[6] * b.m[0] + m[7] * b.m[1] + m[8] * b.m[2];
        t.m[7] = m[6] * b.m[3] + m[7] * b.m[4] + m[8] * b.m[5];
        t.m[8] = m[6] * b.m[6] + m[7] * b.m[7] + m[8] * b.m[8];
        return t;
    }
};
inline M4::M4(const M33& a)
{
    m[0][0] = a.m[0]; m[0][1] = a.m[1]; m[0][2] = a.m[2]; m[0][3] = 0.0f;
    m[1][0] = a.m[3]; m[1][1] = a.m[4]; m[1][2] = a.m[5]; m[1][3] = 0.0f;
    m[2][0] = a.m[6]; m[2][1] = a.m[7]; m[2][2] = a.m[8]; m[2][3] = 0.0f;
    m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
struct Quat {
    Vec3f v;
    F32 w;
    Quat() {}
    Quat(const Quat& q) { v.x = q.v.x; v.y = q.v.y; v.z = q.v.z; w = q.w; }
    M33 Matrix() const
    {
        M33 r;
        PORT_TEMP0(M4, m);
        fn_8020FA64(this, &m);
        r.Set(m);
        return r;
    }
    void Set(const M33& r)
    {
        PORT_TEMP(M4, m)(r);
        fn_8020F814(&m, this);
    }
    Vec3f Axis() const { return v; }
};
// Follows a path; embedded in the platform.
struct FollowBase {
    GP(void) owner; GP(void) path;
    char p8[0x44 - 8];
    Vec3f pos;          // +0x44
    Quat rot;           // +0x50
    F32 yaw;            // +0x60
    char p64[0x98 - 0x64];
    S32 euler;          // +0x98
    S32 f9c;
};
struct Follow : FollowBase {
    VS3(a) virtual void Step(float);
    int Euler() const { return euler; }
};
struct Move {
    Vec3f from, to, velFrom, velTo; S32 mask; S32 kind; F32 t; F32 t0; F32 dur;
};
struct ObjBase { char p0[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS3(g) virtual int Linked(); VS2(h) virtual int Frozen(); };
struct Obj : ObjBase {
    Vec3f pos;          // 0x34
    M33 rot;            // 0x40
    Vec3f vel;          // 0x64
    Vec3f spin;         // 0x70
    char p7c[0x2a0 - 0x7c];
    Vec3f ang;          // 0x2a0
    char p2ac[0x314 - 0x2ac];
    M33 rest;           // 0x314
    char p338[0x3a4 - 0x338];
    GP(Obj) parent;     // 0x3a4
    Vec3f local;        // 0x3a8
    char p3b4[4];
    S32 f3b8;
    char p3bc[0x40c - 0x3bc];
    Follow follow;      // 0x40c
    S32 following;      // 0x4b0
    char p4b4[8];
    S32 moving;         // 0x4bc
    Vec3f prev;         // 0x4c0
    Vec3f prevVel;      // 0x4cc
    GP(Move) move;      // 0x4d8
    F32 speed;          // 0x4dc
    Vec3f push;         // 0x4e0
    // y and z of these are reached through a pointer in the original
    Vec3f& Ang() { return ang; }
    Vec3f& Vel() { return vel; }
    Vec3f& Prev() { return prev; }
    int Active() { int r = 0; if (!Frozen()) r = f3b8 == 0; return r; }
};
extern "C" {
int fn_801E2870(Obj*, int);
Obj* fn_80250C08(Obj*);
}
static inline float Clamp(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
// Cubic from p0 to p1 with end velocities v0 and v1.
static inline float Hermite(float p0, float p1, float v0, float v1, float t)
{
    float d = p1 - p0;
    float a = d * -2.0f + (v0 + v1);
    float b = d * 3.0f + (v0 * -2.0f - v1);
    return ((a * t + b) * t + v0) * t + p0;
}
// Platform update. Following a path (+0x40c): takes position and orientation (Euler or quaternion) from it, the spin
// from the rotation relative to the rest frame (+0x314), and the velocity from the step. Timed move (+0x4d8): linear
// or Hermite on the axes in the mask, free motion on the others. Otherwise: velocity overrides (+0x4e0), then free
// motion that keeps the platform at its place on the object it is attached to.
extern "C" void fn_801E2C4C(Obj* o, float dt)
{
    if (!o->Active()) return;
    if (o->following) {
        o->follow.pos = o->prev;
        (&o->follow)->Step(dt);
        o->pos = o->follow.pos;
        if (o->Linked()) {
            if (o->follow.Euler()) {
                o->Ang().y = o->follow.yaw;
                o->rot.SetEuler(o->ang);
            } else {
                PORT_TEMP(Quat, q)(o->follow.rot);
                o->rot = q.Matrix();
                fn_8020D0D8(&o->rot, &o->ang);
            }
            M33 d = o->rot.MulT(o->rest);
            PORT_TEMP0(Quat, q);
            q.Set(d);
            o->spin = q.Axis();
            float l = o->spin.Length();
            if (IsZero(l, 1.0f)) o->spin.Set(0.0f, 1.0f, 0.0f);
            else o->spin *= 1.0f / l;
            float a = 2.0f * Atan2(l, q.w);
            if (IsZero(dt, a)) o->spin.Set(0.0f, 0.0f, 0.0f);
            else o->spin *= a / dt;
        }
        o->vel = o->pos - o->prev;
        if (dt != 0.0f) o->vel *= 1.0f / dt;
    } else if (o->moving) {
        o->move->t = o->move->t0 + dt;
        float s = Clamp(o->move->t / o->move->dur, 0.0f, 1.0f);
        if (o->move->kind == 0) {
            if (o->move->mask & 1) o->pos.x = o->move->from.x + (o->move->to.x - o->move->from.x) * s;
            if (o->move->mask & 2) o->pos.y = o->move->from.y + (o->move->to.y - o->move->from.y) * s;
            if (o->move->mask & 4) o->pos.z = o->move->from.z + (o->move->to.z - o->move->from.z) * s;
        } else if (o->move->kind == 1) {
#define CURVE(bit, c) \
            if (o->move->mask & bit) { \
                o->pos.c = Hermite(o->move->from.c, o->move->to.c, o->move->velFrom.c, o->move->velTo.c, s); \
                if (!(__builtin_fabsf(dt) < 1e-7f)) o->Vel().c = (o->pos.c - o->Prev().c) / dt; \
            }
            CURVE(1, x)
            CURVE(2, y)
            CURVE(4, z)
        }
        Vec3f p = o->Prev() + o->Vel() * dt;
        if (!(o->move->mask & 1)) o->pos.x = p.x;
        if (!(o->move->mask & 2)) o->pos.y = p.y;
        if (!(o->move->mask & 4)) o->pos.z = p.z;
        if (o->move->t >= o->move->dur) {
            fn_801E2870(o, 0);
            if (o->move->mask & 1) { o->Vel().x = o->move->velTo.x; o->pos.x = o->move->to.x; }
            if (o->move->mask & 2) { o->Vel().y = o->move->velTo.y; o->pos.y = o->move->to.y; }
            if (o->move->mask & 4) { o->Vel().z = o->move->velTo.z; o->pos.z = o->move->to.z; }
        }
    } else {
        if (o->push.x != 3.39e38f) { o->Vel().x = o->push.x; o->push.x = 3.39e38f; }
        if (o->push.y != 3.39e38f) { o->Vel().y = o->push.y; o->push.y = 3.39e38f; }
        if (o->push.z != 3.39e38f) { o->Vel().z = o->push.z; o->push.z = 3.39e38f; }
        o->pos = o->prev + o->vel * dt;
        if (o->parent) {
            Obj* r = fn_80250C08(o);
            if (r == o->parent) {
                Vec3f w = o->local * r->rot + r->pos;
                o->pos += w - o->prev;
            }
        }
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=1,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=4
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=6
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=4
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=6
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=4
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=6
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=7,0x9271003c=0x3f000000,0x92710040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=5,0x9271003c=0x3f000000,0x92710040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=7,0x9271003c=0x40000000,0x92710040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=0,a1+0x3a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=0,a1+0x3a4=0,a1+0x4e0=0x7f7f0906,a1+0x4e8=0x7f7f0906
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0,fn_80250C08=0x92720000 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=0,a1+0x3a4=0x92720000,a1+0x4e4=0x7f7f0906
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0,fn_80250C08=0x92730000 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=0,a1+0x3a4=0x92720000

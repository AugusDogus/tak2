// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.5 PPC_POKE=a1+0x60=0,a1+0x80=0x3f800000,a1+0x84=0x40000000,a1+0x88=0x40400000,a1+0x8c=0x40800000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=f1=1e-20 PPC_POKE=a1+0x84=0,a1+0x8c=0,a1+0xb4=0,a1+0x44=0,a1+0x60=0x0DA24260,a1+0x80=0x3f800000,a1+0x88=0,a1+0xb0=0,a1+0xb8=0
// ppcdiff-run: PPC_ARGS=f1=1e-20 PPC_POKE=a1+0x84=0,a1+0x8c=0,a1+0xb4=0,a1+0x44=0,a1+0x60=0x0DA24260,a1+0x80=0xbf800000,a1+0x88=0,a1+0xb0=0,a1+0xb8=0
// ppcdiff-run: PPC_ARGS=f1=1e-20 PPC_POKE=a1+0x84=0,a1+0x8c=0,a1+0xb4=0,a1+0x44=0,a1+0x60=0x0DA24260,a1+0x80=0,a1+0x88=0,a1+0xb0=0,a1+0xb8=0
#include "port/types.h"
extern "C" {
float fn_8018CF54(float);   // sqrtf
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
float fn_8018C24C(float, float);   // atan2f
extern F32 lbl_80406F6C, lbl_80406F68;   // 2 pi, pi
extern F32 lbl_804050B4, lbl_804050B8, lbl_804050BC, lbl_804050C0;
}
struct Vec2 {
    F32 x, y;
    Vec2() {}
    Vec2(float ax, float ay) { x = ax; y = ay; }
    void Zero() { y = 0.0f; x = 0.0f; }
    Vec2 operator+(const Vec2& o) const { Vec2 r; r.x = x + o.x; r.y = y + o.y; return r; }
    Vec2 operator-(const Vec2& o) const { Vec2 r; r.x = x - o.x; r.y = y - o.y; return r; }
    Vec2 operator*(float k) const { Vec2 r; r.x = x * k; r.y = y * k; return r; }
    void operator*=(float k) { x *= k; y *= k; }
    void operator-=(const Vec2& o) { x -= o.x; y -= o.y; }
    void SetPerp(const Vec2& o) { x = o.y; y = -o.x; }
    float Dot(const Vec2& o) const { return x * o.x + y * o.y; }
    float LenSq() const { return x * x + y * y; }
    float Length() const { return fn_8018CF54(LenSq()); }
};
struct Motion { Vec2 vel, acc; };
struct Vehicle {
    char p0[0x44];
    F32 drag;
    char p48[0x54 - 0x48];
    F32 limit, limitSq, load, active;
    Motion out;
    F32 speed, heading;
    char p7c[4];
    Motion cur;
    char p90[0xb0 - 0x90];
    Vec2 push;
    U32 flags;
};
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Heading(const Vec2& v) { return Atan2(v.x, -v.y); }
static inline Vec2 Project(const Vec2& a, const Vec2& b) { return b * b.Dot(a) * (1.0f / b.LenSq()); }
// Ground vehicle step in the XZ plane. Fields: speed limit +0x54, flat-speed limit +0x58, mode +0x60, velocity +0x64/+0x68,
// acceleration +0x6c/+0x70, speed +0x74, heading +0x78, heading dir +0x80/+0x84, wish dir +0x88/+0x8c, external accel +0xb0/+0xb4.
extern "C" void fn_800B0534(Vehicle* p, float dt)
{
    if (dt == 0.0f) return;
    if (p->active == 0.0f) {
        float w = lbl_80406F6C * 4.0f;
        float zeta = -0.3f;
        float k = w * w * dt;
        float inv = 1.0f / ((w * (2.0f * zeta) + k) * dt + 1.0f);
        p->out.acc = (p->cur.acc - p->cur.vel * k) * inv;
        p->out.vel = p->cur.vel + p->out.acc * dt;
        p->speed = p->out.vel.Length();
        return;
    }
    Vec2 drag = p->cur.vel * -p->drag;
    Vec2 gravity(0.0f, p->active * -9.8f);
    Vec2 along, side;
    float d2 = p->cur.vel.LenSq();
    if (d2 != 0.0f && p->cur.acc.LenSq() != 0.0f) {
        Vec2 pr = Project(p->cur.acc, p->cur.vel);
        along = pr * lbl_804050B8;
        Vec2 right;
        right.SetPerp(p->cur.vel);
        side = Project(p->cur.acc, right) * lbl_804050C0;
        if (!(d2 <= p->limitSq) && !(pr.Dot(p->cur.vel) <= 0.0f)) along = pr * lbl_804050BC;
    } else {
        along.Zero();
        side.Zero();
    }
    Vec2 force = drag + gravity + along + side + p->push;
    float len;
    if (d2 == 0.0f || !(p->flags & 0x20000000)) {
        len = lbl_804050B4;
    } else {
        len = p->cur.vel.Length();
        p->cur.vel *= lbl_804050B4 / len;
    }
    float f = len / lbl_804050B4;
    p->out.acc = p->cur.acc + force * dt;
    p->out.vel = p->cur.vel + p->out.acc * dt;
    p->cur.vel *= f;
    p->out.vel *= f;
    p->speed = p->out.vel.Length();
    p->heading = Heading(p->out.vel);
    if (p->speed <= p->limit) return;
    p->speed = p->limit;
    Vec2& v = p->out.vel;
    v.x = fn_8018D424(p->heading) * p->speed;
    v.y = -fn_8018D25C(p->heading) * p->speed;
    if (p->speed == 0.0f) return;
    p->out.acc -= Project(p->out.acc, p->out.vel);
}

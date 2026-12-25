#include "port/types.h"
#include "math/vec.h"
struct Path {
    char pad[0x14];
    virtual void v0();
    virtual Vec3f At(float t);
    virtual Vec3f Dir(float t);
    virtual float Nearest(Vec3f p);
    virtual void v4();
    virtual float Distance(Vec3f p);
};
extern "C" float sinf(float);   // sinf
extern "C" float cosf(float);   // cosf
struct Rot33 {
    F32 m[9];
    Rot33() {}
    Rot33& operator=(const Rot33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    Rot33 operator*(const Rot33& b) const
    {
        Rot33 r;
        r.m[0] = m[0] * b.m[0] + m[1] * b.m[3] + m[2] * b.m[6];
        r.m[1] = m[0] * b.m[1] + m[1] * b.m[4] + m[2] * b.m[7];
        r.m[2] = m[0] * b.m[2] + m[1] * b.m[5] + m[2] * b.m[8];
        r.m[3] = m[3] * b.m[0] + m[4] * b.m[3] + m[5] * b.m[6];
        r.m[4] = m[3] * b.m[1] + m[4] * b.m[4] + m[5] * b.m[7];
        r.m[5] = m[3] * b.m[2] + m[4] * b.m[5] + m[5] * b.m[8];
        r.m[6] = m[6] * b.m[0] + m[7] * b.m[3] + m[8] * b.m[6];
        r.m[7] = m[6] * b.m[1] + m[7] * b.m[4] + m[8] * b.m[7];
        r.m[8] = m[6] * b.m[2] + m[7] * b.m[5] + m[8] * b.m[8];
        return r;
    }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Mover {
    const Rot33& Rot() const { return rot; }
    char p0[0x34];
    Vec3f pos;
    Rot33 rot;
    char p64[0x2a0 - 0x64];
    Vec3f ang;
    char p2ac[0x41c - 0x2ac];
    GP(Path) path[2];
    char p424[0x4b0 - 0x424];
    S32 f4b0;
};
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_80406F70;   // pi/2
struct Clock { F32 dt; char p[0x20]; };
extern Clock lbl_803D5278;
float atan2f(float, float);   // atan2f
void fn_80205D20(Mover*, float, float, float, float);
void CMover_MoveForward(Mover*, float);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }
// True if p is farther from one side than the sides are from each other.
static inline int Outside(const Vec3f& p, const Vec3f& a, const Vec3f& b, float width)
{
    return LenSq(p - a) > width || !(LenSq(p - b) <= width);
}
static inline int Between(const Vec3f& p, const Vec3f& a, const Vec3f& b, float width)
{
    return !(LenSq(p - a) >= width) && LenSq(p - b) < width;
}
// Runs away from `from` without leaving the corridor between the mover's two border paths.
extern "C" void fn_801F68EC(Mover* o, Mover* from, float speed)
{
    Vec3f pos = o->pos;
    Vec3f sideDir, sidePt, otherDir, otherPt, next, a, b;
    float heading = o->ang.y;
    int inside = 1;
    float turn = 3.14f;
    if (!o->path[0]) {
        CMover_MoveForward(o, 0.0f);
        return;
    }
    Path* side;
    Path* other;
    if (!(o->path[0]->Distance(pos) >= o->path[1]->Distance(pos))) {
        side = o->path[0];
        other = o->path[1];
    } else {
        side = o->path[1];
        other = o->path[0];
    }
    float t = side->Nearest(pos);
    side->Distance(pos);
    sidePt = side->At(t);
    sideDir = side->Dir(t);
    float yaw = Atan2(pos.x - sidePt.x, pos.Ref().z - sidePt.z);
    t = other->Nearest(sidePt);
    other->Distance(sidePt);
    otherPt = other->At(t);
    otherDir = other->Dir(t);
    float width = LenSq(sidePt - otherPt);
    int outside;
    if (LenSq(pos - sidePt) > width || !(LenSq(pos - otherPt) <= width)) outside = 1;
    else outside = 0;
    yaw = Atan2(pos.x - from->pos.x, pos.Ref().z - from->pos.z);
    o->f4b0 = 0;
    next = o->rot.Fwd();
    next.Normalize();
    next = pos + next * speed * lbl_803D5278.dt;
    a = side->At(side->Nearest(next));
    b = other->At(other->Nearest(next));
    float w = LenSq(a - b);
    next.y = pos.Ref().y;
    a.y = pos.Ref().y;
    b.y = pos.Ref().y;
    if (!outside) {
        if (Outside(next, a, b, w)) {
            turn = lbl_80406F6C;
            inside = 0;
        }
    }
    if (width < 5.0f || !inside || outside) {
        Vec3f unused, target;   // the first one only takes its stack slot
        Vec3f fwd = o->rot.Fwd();
        Vec3f p;
        fwd.Normalize();
        p = pos + fwd * 2.0f;
        t = side->Nearest(p);
        sideDir = side->Dir(t);
        sidePt = side->At(t);
        otherPt = other->At(other->Nearest(sidePt));
        if (!inside) target = sidePt - (sidePt - otherPt) * 0.1f;
        else target = sidePt - (sidePt - otherPt) * 0.5f;
        yaw = Atan2(target.x - pos.x, target.z - pos.Ref().z);
        if (!(width >= 5.0f) && inside) {
            if (!(__builtin_fabsf(WrapPi(heading - yaw)) <= lbl_80406F70)) {
                p = pos + fwd * 1.5f;
                t = side->Nearest(p);
                sideDir = side->Dir(t);
                sidePt = side->At(t);
                otherPt = other->At(other->Nearest(sidePt));
                target = sidePt - (sidePt - otherPt) * 0.5f;
                yaw = Atan2(target.x - pos.x, target.z - pos.Ref().z);
                WrapPi(heading - yaw);
            }
        }
    } else {
        Vec3f fwd = o->rot.Fwd();
        fwd.Normalize();
        fwd = pos + fwd * 0.25f;
        t = side->Nearest(fwd);
        sideDir = side->Dir(t);
        sidePt = side->At(t);
        if (!(side->Distance(sidePt) >= 4.0f)) {
            float away = Atan2(pos.x - sidePt.x, pos.Ref().z - sidePt.z);
            Vec3f d = pos - sidePt;
            d.Normalize();
            float diff = WrapPi(yaw - away);
            if (!(__builtin_fabsf(diff) <= lbl_80406F70)) {
                float over = __builtin_fabsf(diff) - lbl_80406F70;
                if (!(diff <= 0.0f)) yaw -= over;
                else yaw += over;
            }
        }
    }
    if (outside || !inside) {
        fn_80205D20(o, yaw, turn, 0.0f, 0.0f);
    } else {
        Rot33 m;
        m.SetIdentity();
        m.SetRotY(yaw);
        m = m * o->Rot();
        next = Unit(m.Fwd());
        next = pos + next * speed * lbl_803D5278.dt * 2.0f;
        a = side->At(side->Nearest(next));
        b = other->At(other->Nearest(next));
        w = LenSq(a - b);
        if (Between(next, a, b, w)) fn_80205D20(o, yaw, turn, 0.0f, 0.0f);
    }
    if (!inside) CMover_MoveForward(o, 0.0f);
    else CMover_MoveForward(o, speed);
}

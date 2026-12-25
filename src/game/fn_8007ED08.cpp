#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#include "game/vtab.h"
struct Clock { char pad[0x1c]; F32 dt; char pad20[4]; F32 now; };
struct Rng { S32 a, b; };
// 3x3 matrix: plain copies are word loops, assignment goes member by member.
struct M33 : Mtx33 {
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    M33 operator*(const M33& r) const {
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
        return t;
    }
    M33& Transpose() {
        float a = m[0], b = m[1], c = m[2], d = m[3], e = m[4], f = m[5], g = m[6], h = m[7], i = m[8];
        m[0] = a; m[1] = d; m[2] = g; m[3] = b; m[4] = e; m[5] = h; m[6] = c; m[7] = f; m[8] = i;
        return *this;
    }
    void Invert();
};
struct Xform {
    Vec3f pos; M33 rot;
    void Set(const Vec3f& p, const M33& r) { pos = p; rot = r; }
};
struct Model { char pad[0x5c]; F32 height; };
struct Body;
struct BodyBase {
    char pad0[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS5(f)
    virtual void Push(Vec3f* f, Xform* at);          // 45
    VS8(g) VS8(h) VS3(i)
    virtual int Dead();                              // 65
    virtual void Hit();                              // 66
};
struct Body : BodyBase {
    Vec3f pos; M33 rot; Vec3f vel; char pad70[0x80 - 0x70]; GP(Model) model; char pad84[0x1ec - 0x84];
    Xform mass;                                      // 0x1ec
    Xform local;                                     // 0x21c
    char pad24c[0x350 - 0x24c]; Vec3f spot; F32 timer; char pad360[4]; F32 start; char pad368[0x374 - 0x368];
    GP(Body) owner; char pad378[0x3dc - 0x378]; GP(Body) target;
};
extern "C" {
extern Clock lbl_803D525C;
extern Rng lbl_80405F88;
float fn_801CDFCC(Rng*, float, float);   // random float in [a, b)
void fn_80093CFC(Body*);
void fn_8007FDD0(Body*);
void fn_8020D3A0(M33*, Vec3f*, int, int, int);   // orientation with an axis along dir; out a1=9
int fn_8020CD84(M33*, M33*);             // 3x3 transpose; out a2=9
void fn_801B05A4(Body*);
}
inline void M33::Invert() { M33 t; if (fn_8020CD84(this, &t)) *this = t; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}

// Flying pest AI: during the spawn delay just keep pushing toward its spot (+0x350). With a
// living target (+0x3dc) chase it (aim at half its model height) and sting when within 2 units
// once per second; a dead target is released. Without one, wander around the owner (+0x374):
// every quarter second pick a random point near it in the owner's frame. Then face along the
// velocity, push toward the aim point and brake along the velocity (owns its literals).
extern "C" void fn_8007ED08(Body* o)
{
    Clock* c = &lbl_803D525C;
    o->timer += c->dt;
    if (o->start + 0.75f > c->now) {
        o->Push(&o->spot, &o->local);
        return;
    }
    Body* t = o->target;
    float push = 100.0f, brake = -50.0f;
    float lift;
    Vec3f d;
    if (t && !t->Dead()) {
        lift = o->target->model->height * 0.5f;
        d = o->target->pos - o->pos;
        if (LenSq(d) < 4.0f && o->timer > 1.0f) {
            t->Hit();
            o->timer = 0.0f;
        }
    } else {
        if (t) fn_80093CFC(t);
        fn_8007FDD0(o);
        push = 50.0f;
        brake = -25.0f;
        lift = 3.0f;
        d = o->owner->pos - o->pos;
        if (o->timer > 0.25f) {
            Vec3f r; r.x = 0.0f; r.y = 0.0f; r.z = 0.0f;
            r.x = fn_801CDFCC(&lbl_80405F88, -7.5f, 7.5f);
            r.y = fn_801CDFCC(&lbl_80405F88, -2.0f, 0.0f);
            r.z = fn_801CDFCC(&lbl_80405F88, -1.0f, 5.0f);
            r = r * o->owner->rot;
            d += r;
            o->spot = d;
            o->timer = 0.0f;
        } else {
            d = o->spot;
        }
    }
    Vec3f v = o->vel;
    if (Normalize(v)) {
        M33 look;
        fn_8020D3A0(&look, &v, 2, 1, 1);
        M33 base = o->local.rot;
        base.Invert();
        M33 r = look * base;
        r.Transpose();
        look = r;
        o->mass.Set(o->mass.pos, look);
        fn_801B05A4(o);
    }
    AddY(d, lift);
    Normalize(d);
    Vec3f a = d * push;
    o->Push(&a, &o->local);
    Vec3f e = o->vel;
    Normalize(e);
    Vec3f b = e * brake;
    o->Push(&b, &o->local);
}

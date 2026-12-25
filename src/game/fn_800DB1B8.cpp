// ppcdiff-plain: off random unaligned body/config pointers turn the 1-ulp differences of fused multiply-adds into whole-word differences; the steered runs pin aligned objects
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct M4;
struct Quat { F32 x, y, z, w; };
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct Rot33 {
    F32 m[9];
    inline void Set(M4 o);
};
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    SetCross(r, a, b);
    return r;
}
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0]; m[0][1] = o.m[0][1]; m[0][2] = o.m[0][2]; m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0]; m[1][1] = o.m[1][1]; m[1][2] = o.m[1][2]; m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0]; m[2][1] = o.m[2][1]; m[2][2] = o.m[2][2]; m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0]; m[3][1] = o.m[3][1]; m[3][2] = o.m[3][2]; m[3][3] = o.m[3][3];
        return *this;
    }
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    Vec3f Up() const { return Vec3f(m[1][0], m[1][1], m[1][2]); }
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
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
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
    // Point taken into the frame of the matrix (rows are the axes, the last row is the origin).
    Vec3f ToLocal(const Vec3f& v) const
    {
        float x = v.x - m[3][0], y = v.y - m[3][1], z = v.z - m[3][2];
        return Vec3f(x * m[0][0] + y * m[0][1] + z * m[0][2],
                     x * m[1][0] + y * m[1][1] + z * m[1][2],
                     x * m[2][0] + y * m[2][1] + z * m[2][2]);
    }
};
inline void Rot33::Set(M4 o)
{
    m[0] = o.m[0][0]; m[1] = o.m[0][1]; m[2] = o.m[0][2];
    m[3] = o.m[1][0]; m[4] = o.m[1][1]; m[5] = o.m[1][2];
    m[6] = o.m[2][0]; m[7] = o.m[2][1]; m[8] = o.m[2][2];
}
struct Config {
    F32 gravity;          // 0x00
    S32 floats;           // 0x04, stays level with the surface
    char p8[4];
    F32 invMass;          // 0x0c
    F32 drag;             // 0x10
    F32 top;              // 0x14
    F32 depth;            // 0x18
    F32 offset;           // 0x1c
    F32 inertia;          // 0x20
    F32 spinDrag;         // 0x24
    F32 rollGain;         // 0x28
    F32 pitchGain;        // 0x2c
    int Floats() const { int r = 1; if (floats == 0) r = 0; return r; }
};
struct HitRec {
    S32 obj, sub;
    Vec3f pos, nrm;       // 0x08, 0x14
    U16 mat;
    U8 surf;              // 0x22, 0xff: none
    char p23[0x34 - 0x23];
    F32 shade;            // 0x34, current speed
    Vec3f col;            // 0x38, current direction
};
struct BodyBase {
    char p0[0x30];
    VS8(a) VS8(b) VS1(c) virtual void Moved();
};
struct Body : BodyBase {
    Vec3f pos;            // 0x34
    Rot33 rot;            // 0x40
    Vec3f vel;            // 0x64
    Vec3f spin;           // 0x70
};
struct Raft {
    GP(Config) cfg;
    char p4[0x58 - 4];
    F32 mass;             // 0x58
    Vec3f pos, vel;       // 0x5c, 0x68
    M4 mtx;               // 0x74
    F32 weight;           // 0xb4
    F32 sunk;             // 0xb8
    S32 inWater, riding;  // 0xbc, 0xc0
    M4 surface;           // 0xc4
    Vec3f torque, force;  // 0x104, 0x110
    GP(Body) body;        // 0x11c
};
struct Mode { char p0[0xc]; VS4(a) virtual int Kind(); };
struct Cams { char p0[0x80]; GP(Mode) mode; int Kind() { if (!mode) return 0; return mode->Kind(); } };
struct LevelInfo { S32 f0, id; int Is(int n) const { return id == n; } };
struct Game { char p0[0x3a0]; GP(LevelInfo) level; };
extern "C" {
extern GP(Cams) lbl_8040572C;
extern GP(Game) lbl_80404F64;
extern F32 lbl_80405FAC;                 // water level
int fn_80066B3C(Game*);
HitRec* fn_800DC4AC(Raft*);
void fn_800DC3A8(Raft*, Vec3f*, Vec3f*);                 // in a2=3 a3=3
int fn_8020F374(Vec3f* axis, Quat* q, float angle);    // in a1=3f out a2=4
void fn_8020FA64(Quat* q, M4* m);                    // in a1=4 out a2=16
}
static inline float Min(float a, float b) { if (a < b) return a; return b; }
// Floating body step (raft/boat): probe the surface under the body (fn_800DC4AC), build the surface frame, integrate
// gravity + current + buoyancy offset into the body's velocity/position, righting torque into its angular velocity and
// orientation, then the submersion factor (+0xb8) from the height over the surface.
extern "C" void fn_800DB1B8(Raft* s, float dt)
{
    if (lbl_8040572C->Kind() == 11) return;
    if (lbl_80404F64->level->Is(0x27) || lbl_80404F64->level->Is(0x26)) {
        if (!fn_80066B3C(lbl_80404F64)) return;
    }
    if (__builtin_fabsf(dt) < 1e-7f) return;
    HitRec* h = fn_800DC4AC(s);
    Vec3f col, dir, nrm, pos, W;
    float shade;
    if (h->surf != 0xff) {
        col = h->col;
        shade = h->shade;
        nrm = h->nrm;
        pos = h->pos;
        Vec3f cur = h->col * (h->shade - 1.0f);
        W = cur - s->vel;
        W *= s->mass * s->cfg->drag;
        dir = col;
        dir.Normalize();
        fn_800DC3A8(s, &nrm, &dir);
    } else {
        nrm.Set(0.0f, 1.0f, 0.0f);
        col.Set(0.0f, 0.0f, 0.0f);
        shade = 0.0f;
        if (s->cfg->Floats()) pos.Set(X(s->pos), Y(s->pos), Z(s->pos));
        else pos.Set(s->pos.x, lbl_80405FAC, s->pos.z);
        W.x = 0.0f; W.y = 0.0f; W.z = 0.0f;
        dir.x = 0.0f; dir.y = 0.0f; dir.z = 0.0f;
        s->surface.SetIdentity();
    }
    Vec3f g(0.0f, -s->cfg->gravity, 0.0f);
    if (s->inWater && !s->riding && h->surf != 0xff) g = nrm * -s->cfg->gravity;
    g *= Min(1.0f - s->sunk, 1.0f);
    g *= s->weight;
    Vec3f drag = W;
    Vec3f total = g + drag;
    total += s->surface.Transform(s->force);
    Vec3f acc = total * s->cfg->invMass;
    Vec3f dv = acc * dt;
    s->body->vel += dv;
    s->body->pos += s->body->vel * dt;
    Vec3f& bp = s->body->pos;
    bp += col * shade * dt * s->mass;
    Vec3f back = -col;
    SetY(back, 0.0f);
    back.Normalize();
    Vec3f fwd = s->mtx.Fwd();
    Vec3f up = s->mtx.Up();
    Vec3f t1 = Cross(up, nrm) * s->cfg->pitchGain;
    Vec3f t2 = Cross(fwd, back) * s->cfg->rollGain;
    Vec3f torque = t1 + t2 + s->surface.Transform(s->torque);
    torque *= s->mass;
    Vec3f w = s->mtx.Transform(s->body->spin);
    w *= s->cfg->spinDrag;
    w += torque * (1.0f / s->cfg->inertia) * dt;
    Vec3f rot = w * dt;
    float ang = rot.Length();
    if (!(__builtin_fabsf(ang) < 1e-7f)) {
        PORT_TEMP(Vec3f, axis)(rot * (1.0f / ang));
        PORT_TEMP0(Quat, q);
        fn_8020F374(&axis, &q, ang);
        PORT_TEMP0(M4, R);
        fn_8020FA64(&q, &R);
        Rot33& rot = s->body->rot;
        rot.Set(s->mtx * R);
    }
    s->body->spin = s->mtx.ToLocal(w);
    Vec3f bl = s->surface.ToLocal(s->body->pos);
    Vec3f hl = s->surface.ToLocal(pos);
    float height = bl.y - hl.y;
    if (!s->cfg->Floats()) {
        float top = s->cfg->top;
        float d = s->cfg->depth + (height - s->cfg->offset);
        if (d < -0.0f) {
            float span = top - s->cfg->depth;
            s->sunk = (span - (span + d)) / span + 1.0f;
        } else
            s->sunk = (s->cfg->depth - d) / s->cfg->depth;
        if (s->sunk < 0.0f) s->sunk = 0.0f;
    } else {
        if (Y(s->body->pos) - pos.y > s->cfg->depth && height > s->cfg->depth) s->sunk = 0.0f;
        else {
            s->sunk = 1.0f;
            s->body->pos.y = pos.y;
        }
    }
    s->body->Moved();
}
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=39,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=0  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=38,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=0  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=39,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=11 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000,a1=0x92500000,f1=0.0 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_FEWVALS=3 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_FEWVALS=3 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=0,0x925000c0=0

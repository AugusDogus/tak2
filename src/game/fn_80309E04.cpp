#include "port/types.h"
extern "C" float fn_8018CF54(float x);  // sqrtf (libm)

// True if f is zero/denormal, or negligible relative to ref (compares float exponents).
static inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
struct Vec2f {
    F32 x, y;
    Vec2f() {}
    Vec2f(float ax, float ay) { x = ax; y = ay; }
};
// Vec3f with component accessors: the constructor and the operators go through them. The accessors stand before their
// users, g++ 2.95 inlines a member only below its definition.
struct Vec3f {
    F32 x, y, z;
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    void SetX(float v) { x = v; }
    void SetY(float v) { y = v; }
    void SetZ(float v) { z = v; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { SetX(ax); SetY(ay); SetZ(az); }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(X() + o.X(), Y() + o.Y(), Z() + o.Z()); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(X() * o.X(), Y() * o.Y(), Z() * o.Z()); }
    Vec3f operator*(float s) const { return Vec3f(X() * s, Y() * s, Z() * s); }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    float Sum() const { float s = X(); s += Y(); s += Z(); return s; }
    const Vec3f& Ref() const { return *this; }
    float Length() const { return fn_8018CF54((*this * *this).Ref().Sum()); }
    void Normalize() {
        float l = Length();
        if (!IsZero(l, 1.0f)) *this *= 1.0f / l;
    }
};

// Homogeneous vector / colour: arithmetic is done on xyz, results carry w = 1.
struct V4 {
    F32 x, y, z, w;
    V4() {}
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    float W() const { return w; }
    V4(float ax, float ay, float az, float aw = 1.0f) { x = ax; y = ay; z = az; w = aw; }
    V4 operator+(const V4& o) const { return V4(X() + o.X(), Y() + o.Y(), Z() + o.Z()); }
    V4 operator-(const V4& o) const { return V4(X() - o.X(), Y() - o.Y(), Z() - o.Z()); }
    V4 operator*(float s) const { return V4(X() * s, Y() * s, Z() * s); }
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    const V4& Ref() const { return *this; }
    void Assign(const V4& o) { Set(o.X(), o.Y(), o.Z(), o.W()); }
    V4 operator*=(float s) { Assign((*this * s).Ref()); return *this; }
    V4 operator+=(const V4& o) { Assign((*this + o).Ref()); return *this; }
};
struct M4;
struct RMtx;
extern "C" {
RMtx* fn_802C137C(RMtx*, const RMtx*);  // copy of a render matrix
M4* fn_8000FBA0(M4*, const M4*);         // out-of-line copy of M4::operator=
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
float fn_8018D35C(float);                // floor
float fn_8018C698(float, float);         // fmod
float fn_802F4430(char*, float, float);  // noise
extern const F32 lbl_80406F6C;           // 2 * pi
extern char lbl_803E3BFC[];              // noise generator state
extern S32 lbl_803D6BF0[];               // debug: force the flat colour
}
struct M4 {
    F32 m[4][4];
    M4() {}
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    M4& SetScaleY(float y)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
        return *this;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRow(int i, const Vec3f& v) { m[i][0] = v.x; m[i][1] = v.y; m[i][2] = v.z; }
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
};
// Render matrix.
struct RMtx {
    F32 m[4][4];
    RMtx() {}
    // full 4x4 product
    void Mul(const RMtx& a, const RMtx& b)
    {
        float b00 = b.m[0][0], b01 = b.m[0][1], b02 = b.m[0][2], b03 = b.m[0][3];
        float b10 = b.m[1][0], b11 = b.m[1][1], b12 = b.m[1][2], b13 = b.m[1][3];
        float b20 = b.m[2][0], b21 = b.m[2][1], b22 = b.m[2][2], b23 = b.m[2][3];
        float b30 = b.m[3][0], b31 = b.m[3][1], b32 = b.m[3][2], b33 = b.m[3][3];
        float x, y, z, w;
        PORT_TEMP0(RMtx, t);
        x = a.m[0][0]; y = a.m[0][1]; z = a.m[0][2]; w = a.m[0][3];
        t.m[0][0] = x * b00 + y * b10 + z * b20 + w * b30;
        t.m[0][1] = x * b01 + y * b11 + z * b21 + w * b31;
        t.m[0][2] = x * b02 + y * b12 + z * b22 + w * b32;
        t.m[0][3] = x * b03 + y * b13 + z * b23 + w * b33;
        x = a.m[1][0]; y = a.m[1][1]; z = a.m[1][2]; w = a.m[1][3];
        t.m[1][0] = x * b00 + y * b10 + z * b20 + w * b30;
        t.m[1][1] = x * b01 + y * b11 + z * b21 + w * b31;
        t.m[1][2] = x * b02 + y * b12 + z * b22 + w * b32;
        t.m[1][3] = x * b03 + y * b13 + z * b23 + w * b33;
        x = a.m[2][0]; y = a.m[2][1]; z = a.m[2][2]; w = a.m[2][3];
        t.m[2][0] = x * b00 + y * b10 + z * b20 + w * b30;
        t.m[2][1] = x * b01 + y * b11 + z * b21 + w * b31;
        t.m[2][2] = x * b02 + y * b12 + z * b22 + w * b32;
        t.m[2][3] = x * b03 + y * b13 + z * b23 + w * b33;
        x = a.m[3][0]; y = a.m[3][1]; z = a.m[3][2]; w = a.m[3][3];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + w * b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + w * b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + w * b32;
        t.m[3][3] = x * b03 + y * b13 + z * b23 + w * b33;
        fn_802C137C(this, &t);
    }
};
static inline Vec3f operator*(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
static inline V4 Project(const Vec3f& v, const RMtx& M)
{
    V4 r;
    r.x = v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0];
    r.y = v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1];
    r.z = v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2];
    r.w = v.x * M.m[0][3] + v.y * M.m[1][3] + v.z * M.m[2][3] + M.m[3][3];
    return r;
}
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.X(), -v.Y(), -v.Z()); }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b) { r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a)); }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{ Vec3f r; SetCross(r, a, b); return r; }
static inline float Clamp(float v, float lo, float hi)
{
    float r;
    if (!(v >= lo)) r = lo;
    else if (!(v <= hi)) r = hi;
    else r = v;
    return r;
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline V4 Max(const V4& a, const V4& b) { return V4(Max(b.x, a.x), Max(b.y, a.y), Max(b.z, a.z), Max(b.w, a.w)); }
static inline V4 Min(const V4& a, const V4& b) { return V4(Min(b.x, a.x), Min(b.y, a.y), Min(b.z, a.z), Min(b.w, a.w)); }
static inline U32 Pack(const V4& c, float alpha)
{
    float r = Clamp(c.x * 2.0f, 0.0f, 255.0f);
    float g = Clamp(c.y * 2.0f, 0.0f, 255.0f);
    float b = Clamp(c.z * 2.0f, 0.0f, 255.0f);
    float a = Clamp(alpha * 2.0f, 0.0f, 255.0f);
    return ((int)r << 24) | ((int)g << 16) | ((int)b << 8) | (int)a;
}
struct Curve {
    GP(F32) tbl;
    F32 n;
    float Nearest(float t)
    {
        t = fn_8018C698(t, 1.0f);
        return tbl[(int)(t * n + 0.5f)];
    }
    float Lerp(float t)
    {
        float x = fn_8018C698(t, 1.0f) * n;
        float fl = fn_8018D35C(x);
        float ce = fn_8018D35C(x + 1.0f);
        float a = tbl[(int)fl];
        float b = tbl[(int)ce];
        return (b - a) * (x - fl) + a;
    }
};
// Wave generator: kind 1 sine, 2 cosine, 3 noise, 4 table lookup, 5 interpolated table.
struct Wave {
    S32 kind;
    F32 freq, amp;
    Curve c;
    float Eval(float t, float ph)
    {
        switch (kind) {
        case 1: return amp * fn_8018D424(t * freq + ph);
        case 2: return amp * fn_8018D25C(t * freq + ph);
        case 3: return amp * fn_802F4430(lbl_803E3BFC, fn_8018C698(t * freq + ph, freq), freq);
        case 4: return amp * c.Nearest(t + ph);
        case 5: return amp * c.Lerp(t + ph);
        }
        return 0.0f;
    }
};
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; char pad2[8]; S32 uvOff; };
struct VertBuf {
    GP(VbDesc) d;
    Vec3f& Pos(int i) { return *(Vec3f*)(d->data + i * d->stride); }
    U32& Color(int i) { return *(U32*)(d->data + (i * d->stride + d->colorOff)); }
    Vec2f& UV(int i) { return *(Vec2f*)(d->data + (i * d->stride + d->uvOff)); }
};
struct Fx {
    char pad0[0x48];
    Vec3f pos, dir;
    F32 attack, hold, decay;
    char pad6c[8];
    F32 time, age, level;
    S32 sides, rings;
    F32 scale, key, life;
    GP(Wave) wave;
    F32 phaseScale;
    S32 randomPhase, looping;
    GP(F32) phase;
    GP(char) mesh;
    GP(VertBuf) vb;
    char padb0[8];
    V4 c0, c1, c2;
    F32 a0, a1, a2;
    F32 twist, period, shift, spin, pull;
};
extern "C" {
extern S32 lbl_8040610C, lbl_80406110;   // guards of the two function-level statics
extern V4 lbl_803E7590, lbl_803E75A0;    // colour ceiling (255) and floor (0)
void fn_802C0C7C(VertBuf*);              // lock vertex buffer
void fn_802C0E3C(VertBuf*);              // unlock vertex buffer
RMtx* fn_802BA2CC(int);                  // camera matrix
}

// Builds the vertices of a tapering tube ("tornado"/beam effect) `p`: (count+1) rings (p+0x84) of p+0x80
// vertices along the axis p+0x54 from the origin p+0x48. Per ring: colour and alpha are a three-key
// gradient (p+0xb8/0xc8/0xd8, alpha p+0xe8/0xec/0xf0, keys at time p+0x8c and p+0x90) scaled by the
// intensity p+0x7c; the ring is twisted around the axis and shifted back along it. Per vertex: position on
// the ring (radius = running length), displaced along the axis by the wave generator p+0x94, packed colour,
// and a projected screen-space texture coordinate from M * camera.
extern "C" void fn_80309E04(Fx* p, RMtx* M)
{
    if (!lbl_8040610C) {
        lbl_803E7590.Set(255.0f, 255.0f, 255.0f, 255.0f);
        lbl_8040610C = 1;
    }
    if (!lbl_80406110) {
        lbl_803E75A0.Set(0.0f, 0.0f, 0.0f, 0.0f);
        lbl_80406110 = 1;
    }
    fn_802C0C7C(p->vb);
    float step = p->life / (float)p->rings;
    float t = 0.0f;
    RMtx X;
    {
        PORT_TEMP0(RMtx, r);
        RMtx& q = r;
        q.Mul(*M, *fn_802BA2CC(0));
        X = q;
    }
    for (int i = 0; i < p->rings + 1; i++) {
        V4 c;
        float a, fade;
        if (!(t >= p->key)) {
            float u = t / p->key;
            fade = 1.0f;
            c = (p->c1 - p->c0) * u + p->c0;
            a = (p->a1 - p->a0) * u + p->a0;
        } else {
            float k0 = 0.0f, k1 = 1.0f;
            fade = (t - p->key) / (p->life - p->key);
            if (!(fade >= k0)) fade = k0;
            else if (!(fade <= k1)) fade = k1;
            c = (p->c2 - p->c1) * fade + p->c1;
            a = (p->a2 - p->a1) * fade + p->a1;
            fade = 1.0f - fade;
        }
        c *= 128.0f;
        a *= 128.0f;
        V4 mid(128.0f, 128.0f, 128.0f, 0.0f);
        V4 k = (c - mid) * p->level + mid;
        float al = a * p->level;
        c = Min(Max(k, lbl_803E75A0), lbl_803E7590);
        a = Min(Max(al, 0.0f), 128.0f);
        U32 col = Pack(c, a);
        if (lbl_803D6BF0[0]) col = 0x80000080;
        float s;
        if (p->period == 0.0f) s = fn_8018D424(p->shift);
        else s = fn_8018D424(p->shift + p->age / p->period);
        M4 R;
        float w = p->twist * p->level * p->level * s * lbl_80406F6C;
        float q = 1.0f - t / p->life;
        q *= q;
        R.SetRotZ(w * q + p->spin * q * lbl_80406F6C);
        Vec3f off;
        off = -p->dir * p->pull * (1.0f - t / p->life);
        for (int j = 0; j < p->sides; j++) {
            float ang = lbl_80406F6C / (float)p->sides * (float)j;
            int n = j + i * p->sides;
            float ph;
            if (p->randomPhase == 0) ph = t;
            else ph = p->phase[n];
            Vec3f pt = Vec3f(fn_8018D424(ang), fn_8018D25C(ang), 0.0f) * t;
            Vec3f side = Cross(Vec3f(0.0f, 1.0f, 0.0f), p->dir);
            side.Normalize();
            Vec3f up = Cross(p->dir, side);
            up.Normalize();
            PORT_TEMP0(M4, B);
            B.SetIdentity();
            B.SetRow(0, side);
            B.SetRow(1, up);
            B.SetRow(2, p->dir);
            {
                M4 S;
                B.Mul(B, S.SetScaleY(p->scale));
            }
            Vec3f v;
            if (i != p->rings) v = p->pos + pt * R * B + off;
            else v = p->pos + pt * B + off;
            p->vb->Pos(n) = v + p->dir * fade * p->level * p->wave->Eval(p->age, ph * p->phaseScale);
            p->vb->Color(n) = col;
            v = p->pos + pt * B;
            V4 s = Project(v, X);
            s *= 0.5f / s.w;
            s += V4(0.5f, 0.5f, 0.5f, 0.5f);
            s.x = Clamp(s.x, 0.0f, 1.0f);
            s.y = Clamp(s.y, 0.0f, 1.0f);
            p->vb->UV(n) = Vec2f(s.x, s.y);
        }
        t += step;
    }
    fn_802C0E3C(p->vb);
}
// ppcdiff-run: PPC_POKE=a1+0x84=2,a1+0x80=3
// ppcdiff-run: PPC_POKE=a1+0x84=4,a1+0x80=2,a1+0x8c=0x3f000000,a1+0x90=0x3f800000,0x8040610C=0,0x80406110=0,0x803D6BF0=0,a1+0xf8=0
// ppcdiff-run: PPC_POKE=a1+0x84=4,a1+0x80=2,a1+0x8c=0x3f000000,a1+0x90=0x3f800000,0x8040610C=1,0x80406110=1,0x803D6BF0=1,a1+0x9c=1,a1+0xa4=0x91520000
// ppcdiff-run: PPC_POKE=a1+0x84=0,a1+0x80=2
// ppcdiff-run: PPC_POKE=a1+0x84=-1,a1+0x80=2
// ppcdiff-run: PPC_POKE=a1+0x84=1,a1+0x80=0
// ppcdiff-sweep: poke=0x91500000 PPC_POKE=a1+0x84=3,a1+0x80=2,a1+0x8c=0x3f000000,a1+0x90=0x3f800000,a1+0x94=0x91500000,0x9150000c=0x91510000,a1+0x9c=0

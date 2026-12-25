#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a4=0
// ppcdiff-run: PPC_POKE=0x80406390=0x3f800000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0
// ppcdiff-run: PPC_POKE=0x80406390=0x3f800000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0x90000000,0x90000068=15
// ppcdiff-run: PPC_POKE=0x80406390=0x3f800000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0x90000000,0x90000068=3
// ppcdiff-run: PPC_POKE=0x80406390=0x42c80000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0x90000000,0x90000068=1
// ppcdiff-run: PPC_POKE=0x80406390=0x42c80000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0x90000000,0x90000068=5
// ppcdiff-plain: off random segment lengths make the subdivision loop run to the step limit in most plain trials
#ifndef MATH_VEC_H
#define MATH_VEC_H

//   // F32 / GP(): plain typedefs in the matching build, big-endian wrappers in the host build

// Shared vector/matrix types reconstructed from matched code. Member shapes matter for codegen
// (GCC 2.95 inlining): operators build results with the 3-float constructor, and operator*=
// returns by VALUE, as the original does. Keep new members inline and in this style.

extern "C" float fn_8018CF54(float x);  // sqrtf (libm)

// Float literals land in the including TU's .rodata. A single-function unit cannot own the
// original TU's constant pool, so it can point these at the original constants instead,
// e.g. `extern "C" float lbl_80347410[]; #define VEC_ONE lbl_80347410[0]` before including.
#ifndef VEC_ONE
#define VEC_ONE 1.0f
#endif

// True if f is zero/denormal, or negligible relative to ref (compares float exponents).
inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}

struct Vec2f {
    F32 x, y;
    Vec2f() {}
    Vec2f(float ax, float ay) { x = ax; y = ay; }
};

struct Vec4f {
    F32 x, y, z, w;
    Vec4f() {}
    Vec4f(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
};

// 3x3 matrix, 9 packed floats. Vec3f * Mtx33 treats the vector as a row vector.
struct Mtx33 {
    F32 m[9];
};

struct Vec3f {
    F32 x, y, z;

    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f& operator=(Vec4f v) { x = v.x; y = v.y; z = v.z; return *this; }

    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(x - o.x, y - o.y, z - o.z); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*(const Mtx33& M) const {
        return Vec3f(x * M.m[0] + y * M.m[3] + z * M.m[6],
                     x * M.m[1] + y * M.m[4] + z * M.m[7],
                     x * M.m[2] + y * M.m[5] + z * M.m[8]);
    }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }  // by value, as in the original
    // Returns the sum by value through a temporary, as in the original (fn_80005FD4).
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }

    float Sum() const { return x + y + z; }
    // Ref() matters: the original sums through a reference to the squared temporary.
    const Vec3f& Ref() const { return *this; }
    float Length() const { return fn_8018CF54((*this * *this).Ref().Sum()); }
    Vec3f& Rf() { return *this; }
    void Norm() { float l = Length(); *this *= 1.0f / l; }
    Vec3f& NormR() { float l = Length(); *this *= 1.0f / l; return *this; }
    void Normalize() {
        float l = Length();
        if (!IsZero(l, VEC_ONE)) *this *= VEC_ONE / l;
    }
};

#endif

struct Strip;
struct StripSet;
struct Trail;
struct VertBuf;
extern "C" {
extern F32 lbl_80406390;                 // segment length
extern F32 lbl_80406394;                 // smallest squared step
extern F32 lbl_8040638C;
extern F32 lbl_80405968;
extern F32 lbl_80404870[];               // texture v offset per strip pair
void fn_802C0C7C(VertBuf*);              // lock a dynamic mesh
void fn_802C0E3C(VertBuf*);              // unlock it
void fn_802F68A8(StripSet*, Strip*);     // release a finished strip
Strip* fn_802F67DC(StripSet*);           // new strip
void fn_802F6154(Trail*, Vec3f*, Vec3f*, Vec3f*, Vec3f*);
void fn_80307E5C(Strip*, int, Vec3f*, Vec3f*, float);   // write a vertex pair
}
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; char pad2[8]; S32 uvOff; };
struct VertBuf {
    GP(VbDesc) d;
    void SetPos(int i, const Vec3f& p) { *(Vec3f*)(d->data + i * d->stride) = p; }
    void SetUV(int i, const Vec2f& t) { *(Vec2f*)(d->data + (i * d->stride + d->uvOff)) = t; }
    void SetColor(int i, U32 c) { *(U32*)(d->data + (i * d->stride + d->colorOff)) = c; }
};
struct Strip {
    char pad[0x48];
    VertBuf vb;             // +0x48
    char pad4c[0x68 - 0x4c];
    S32 n;                  // +0x68, vertex pairs in use
    S32 f6c;
    U32 color;              // +0x70
    S32 f74;
    U8 refs;                // +0x78
    void Add(Vec3f* p0, Vec3f* p1, float t)
    {
        fn_80307E5C(this, n++ * 2, p0, p1, t);
    }
    void SetEdge(int idx, Vec3f* p0, Vec3f* p1, float t)
    {
        fn_802C0C7C(&vb);
        vb.SetColor(idx, color);
        vb.SetColor(idx + 1, color);
        vb.SetPos(idx, p0->Ref());
        vb.SetPos(idx + 1, *p1);
        Vec2f a, b;
        a.x = 1.0f;
        b.x = 0.0f;
        a.y = t * lbl_8040638C * lbl_80405968 + lbl_80404870[idx >> 1];
        b.y = a.x;
        vb.SetUV(idx, a);
        vb.SetUV(idx + 1, b);
        fn_802C0E3C(&vb);
    }
};
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Abs(float f) { return __builtin_fabs(f); }
static inline void Normalize(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; Normalize(v.Rf()); return v; }
static inline Vec3f UnitSum(const Vec3f& a, const Vec3f& d) { return Unit(a + d.Ref()); }
static inline void Lerp(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& d, float t, Vec3f* p, Vec3f* n)
{
    *p = a + (b - a) * t;
    Vec3f y = (d - c) * t;
    *n = UnitSum(c, y);
}
struct Trail {
    GP(StripSet) set;
    GP(Strip) strip;
    Vec3f last;
    Vec3f lastDir;
    F32 len;                // +0x20, length since the last cut
    F32 halfWidth;
    void Edge(Vec3f* p, Vec3f* d, Vec3f* l, Vec3f* e) { fn_802F6154(this, p, d, l, e); }
    void NewStrip() { strip = fn_802F67DC(set); strip->refs++; }
};

// Statement macros: do/while (0) counts as one loop level, which is what puts the zero in f31.
#define SET_LEN(r, v) do { (r)->len = (v); } while (0)
#define NEXT_STRIP(r, p0, p1, t) \
    do { (r)->strip->refs--; (r)->NewStrip(); (r)->strip->Add(p0, p1, t); } while (0)

// Ribbon trail: appends the point pos (heading dir, flattened to the XZ plane). Segments of length lbl_80406390 are
// emitted into strips of 16 vertex pairs. on == 0 ends the ribbon.
extern "C" void fn_802F5A18(Trail* r, Vec3f* pos, Vec3f* dir, int on)
{
    if (!on) {
        if (r->strip) {
            r->strip->refs--;
            if (r->strip->n == 1) fn_802F68A8(r->set, r->strip);
            r->strip = 0;
        }
        return;
    }
    Vec3f d = *pos - r->last;
    float distSq = LenSq(d);
    if (distSq < lbl_80406394) return;
    float zero = 0.0f;
    dir->y = zero;
    if (Abs(LenSq(*dir)) < 1e-7f) return;
    Normalize(*dir);
    if (!r->strip) {
        r->NewStrip();
        Vec3f left, right;
        r->Edge(pos, dir, &left, &right);
        r->strip->Add(&left, &right, zero);
        r->last = *pos;
        r->lastDir = *dir;
        SET_LEN(r, zero);
        return;
    }
    float prev = r->len;
    r->len += fn_8018CF54(distSq);
    while (r->len > lbl_80406390) {
        float t = (lbl_80406390 - prev) / (r->len - prev);
        Vec3f p, n;
        Lerp(r->last, *pos, r->lastDir, *dir, t, &p, &n);
        Vec3f left, right;
        r->Edge(&p, &n, &left, &right);
        r->strip->Add(&left, &right, lbl_80406390);
        if (r->strip->n == 16) NEXT_STRIP(r, &left, &right, zero);
        r->len -= lbl_80406390;
        r->last = p;
        r->lastDir = n;
    }
    float t = r->len;
    Vec3f left, right;
    r->Edge(pos, dir, &left, &right);
    Strip* s = r->strip;
    if (s->n == 1) s->Add(&left, &right, t);
    else {
        int i = s->n - 1;
        s->SetEdge(i << 1, &left, &right, t);
    }
    r->last = *pos;
    r->lastDir = *dir;
}

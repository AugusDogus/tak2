#include "port/types.h"
extern "C" float fn_8018CF54(float x);   // sqrtf
// True if f is zero/denormal, or negligible relative to ref (compares float exponents).
static inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
struct Mtx33 { F32 m[9]; };
// math/vec.h's Vec3f, except that + and - read the components through value getters. With plain members the
// addresses of the gravity and the wind stay in the loop body.
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(X() + o.X(), Y() + o.Y(), Z() + o.Z()); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(X() - o.X(), Y() - o.Y(), Z() - o.Z()); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    float Sum() const { return x + y + z; }
    const Vec3f& Ref() const { return *this; }
    float Length() const { return fn_8018CF54((*this * *this).Ref().Sum()); }
};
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
    // matrix times column vector
    Vec3f operator*(const Vec3f& v) const {
        return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2],
                     v.x * m[3] + v.y * m[4] + v.z * m[5],
                     v.x * m[6] + v.y * m[7] + v.z * m[8]);
    }
    Vec3f Row2() const { return Vec3f(m[6], m[7], m[8]); }
    void SetRows(const Vec3f& x, const Vec3f& y, const Vec3f& z) {
        m[0] = x.x; m[1] = x.y; m[2] = x.z;
        m[3] = y.x; m[4] = y.y; m[5] = y.z;
        m[6] = z.x; m[7] = z.y; m[8] = z.z;
    }
};
struct Node;
struct Link { GP(Node) node; M33 rot; Vec3f pos; };
struct Path { char p0[8]; S32 count; GP(Link) links; };
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    float x = a.Y() * b.Z() - b.Y() * a.Z();
    float y = -(a.X() * b.Z() - b.X() * a.Z());
    float z = a.X() * b.Y() - b.X() * a.Y();
    Self(r).Set(x, y, z);
    return r;
}

// Orientation of link i for the matrix m: the direction from the previous link in the frame R = rot * m, normalised
// (fallback axes when it is null or lies on the x axis), the frame built on it, times the link's own rotation.
extern "C" void fn_80240DCC(Path* p, int i, M33* m, M33* out)
{
    M33 R;
    R = p->links[i].rot * *m;
    M33 B;
    Vec3f x, y, z;
    z = R * (p->links[i].pos - p->links[i - 1].pos);
    if (!Normalize(z)) {
        z.Set(0.0f, 0.0f, 1.0f);
        y.Set(0.0f, 1.0f, 0.0f);
    } else if (!(z.x <= 0.99999f)) {
        z.Set(1.0f, 0.0f, 0.0f);
        y.Set(0.0f, 1.0f, 0.0f);
    } else if (!(z.x >= -0.99999f)) {
        z.Set(-1.0f, 0.0f, 0.0f);
        y.Set(0.0f, 1.0f, 0.0f);
    } else {
        y.Set(0.0f, z.z, -z.y);
        Norm(y);
    }
    x = Cross(y, z);
    B.SetRows(x, y, z);
    *out = B * p->links[i].rot;
}

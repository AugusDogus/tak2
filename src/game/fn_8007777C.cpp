#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_80084FD0=0 PPC_ARGS=a4=1
// ppcdiff-run: PPC_RET=fn_80084FD0=1 PPC_ARGS=a4=0
// ppcdiff-run: PPC_RET=fn_80084FD0=1 PPC_ARGS=a4=1 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,a1+0x54=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084FD0=1 PPC_ARGS=a4=1 PPC_POKE=a1+0=0x92600000,0x92600014=0x3f000000,0x92600018=0x3f800000,0x9260001c=0xbf000000,a1+0x54=1 PPC_SEEDSTUB=1
#include "math/vec.h"
struct Beam;
struct Mat3;
extern "C" {
int fn_80084FD0(Beam*, char*, int, Mat3*, Mtx33*, Vec3f*, int, S32*);
int fn_8020DA38(Mat3*, Mat3*, F32*, F32*, F32*, F32*, F32*, F32*);   // decompose
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
struct Mat3 : Mtx33 {
    Mat3() {}
    float E(int i) const { return m[i]; }
    // Diagonal scale matrix.
    Mat3(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
    Mat3& operator=(const Mat3& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetEuler(const Vec3f& ang)
    {
        float a0 = ang.x;
        float s0 = fn_8018D424(a0), c0 = fn_8018D25C(a0);
        float a1 = ang.y;
        float s1 = fn_8018D424(a1), c1 = fn_8018D25C(a1);
        float a2 = ang.z;
        float s2 = fn_8018D424(a2), c2 = fn_8018D25C(a2);
        m[0] = c1 * c2;
        m[1] = s2;
        m[2] = -s1 * c2;
        m[3] = -c0 * c1 * s2 + s0 * s1;
        m[4] = c0 * c2;
        m[5] = c0 * s1 * s2 + s0 * c1;
        m[6] = s0 * c1 * s2 + c0 * s1;
        m[7] = -s0 * c2;
        m[8] = -s0 * s1 * s2 + c0 * c1;
    }
    // *this = *this * r
    void Mul(const Mat3& r)
    {
        Mat3 t;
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
};
// The value getters matter: they decide where cse flushes its table (every 1000 insns) in the function below.
static inline Vec3f operator*(const Vec3f& v, const Mat3& M)
{
    return Vec3f(X(v) * M.E(0) + Y(v) * M.E(3) + Z(v) * M.E(6),
                 X(v) * M.E(1) + Y(v) * M.E(4) + Z(v) * M.E(7),
                 X(v) * M.E(2) + Y(v) * M.E(5) + Z(v) * M.E(8));
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Two points: the corners of a box or the ends of the beam.
struct Seg {
    Vec3f a, b;
    Seg() {}
    void Set(const Vec3f& p, const Vec3f& q) { a = p; b = q; }
};
// Box centred on its origin: bounds and the length of the upper corner.
struct Box {
    S32 kind;
    Vec3f lo, hi;
    F32 radius;
    // Smallest centred box around the corners l and h.
    void Fit(const Vec3f& l, const Vec3f& h)
    {
        {
            Vec3f p = Abs(l);
            Vec3f q = Abs(h);
            hi = Max(p, q);
            lo = Neg(hi);
        }
        radius = hi.Length();
    }
};
struct BeamDef {
    char p0[8];
    Vec3f offset;           // 0x08
    Vec3f angles;           // 0x14
    Vec3f size;             // 0x20
    char p2c[0x50 - 0x2c];
    Vec3f start;            // 0x50
    Vec3f end;              // 0x5c
};
struct Beam {
    GP(BeamDef) def;
    char p4[0x4c - 4];
    F32 scale;              // 0x4c
    S32 h50;
    S32 active;             // 0x54
    Seg last;               // 0x58
    Seg cur;                // 0x70
    Box box;                // 0x88
    char pa8[8];
    Mat3 rot;               // 0xb0
    Vec3f center;           // 0xd4
};
// Beam weapon update for weapon w (definition w->def): get the muzzle frame (fn_80084FD0); if there
// is none or the beam is off, mark it inactive. Otherwise keep the previous ends, place the new ones
// at the definition's offsets (scaled by w->scale) in the muzzle frame, and rebuild the beam's
// oriented box: centre (offset scaled by the muzzle scale), orientation (fixed angles times the
// muzzle rotation) and bounds with the length of the corner. The first active frame copies the ends
// to the previous ones.
extern "C" void fn_8007777C(Beam* w, char* o, int a5, int on, int, int a8, S32* tag)
{
    PORT_TEMP0(Mtx33, buf);
    PORT_TEMP0(Mat3, M);
    PORT_TEMP0(Vec3f, pos);
    if (!fn_80084FD0(w, o, a5, &M, &buf, &pos, a8, tag)) {
        w->active = 0;
        return;
    }
    if (!on) {
        w->active = 0;
        return;
    }
    w->last.Set(w->cur.a, w->cur.b);
    Vec3f start = pos + w->def->start * w->scale * M;
    Vec3f end = pos + w->def->end * w->scale * M;
    PORT_TEMP0(Mat3, rot);
    PORT_TEMP0(F32, sx);
    PORT_TEMP0(F32, sy);
    PORT_TEMP0(F32, sz);
    PORT_TEMP0(F32, k0);
    PORT_TEMP0(F32, k1);
    PORT_TEMP0(F32, k2);
    fn_8020DA38(&M, &rot, &sx, &sy, &sz, &k0, &k1, &k2);
    Vec3f scale(sx, sy, sz);
    w->center = scale * Mat3(w->def->offset) * M + pos;
    Mat3 R;
    R.SetIdentity();
    if (!(LenSq(w->def->angles) <= 0.0f)) R.SetEuler(w->def->angles);
    w->rot = R;
    w->rot.Mul(rot);
    Seg b;
    Vec3f size;
    size = w->def->size * Mat3(scale);
    b.Set(Neg(size * 0.5f * Mat3(scale)), size * 0.5f * Mat3(scale));
    w->box.Fit(b.a, b.b.Ref());
    w->cur.Set(start, end);
    int one = 1;
    if (!w->active) {
        w->last.Set(w->cur.a, w->cur.b);
        w->active = one;
    }
}

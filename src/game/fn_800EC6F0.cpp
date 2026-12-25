// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct M33 : Mtx33 {
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    M33 operator*(const M33& b) const
    {
        M33 r;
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
    Vec3f operator*(const Vec3f& v) const {
        return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2],
                     v.x * m[3] + v.y * m[4] + v.z * m[5],
                     v.x * m[6] + v.y * m[7] + v.z * m[8]);
    }
    Vec3f Row1() const { return Vec3f(m[3], m[4], m[5]); }
    void SetCols(const Vec3f& a, const Vec3f& b, const Vec3f& c)
    {
        m[0] = a.x; m[3] = a.y; m[6] = a.z;
        m[1] = b.x; m[4] = b.y; m[7] = b.z;
        m[2] = c.x; m[5] = c.y; m[8] = c.z;
    }
};
struct Body { char pad0[0x34]; Vec3f pos; M33 rot; Vec3f vel; Vec3f spin; };
struct Surface;
struct Wheel {
    F32 rest;                            // +0x00
    char pad4[0xc - 4]; F32 sideC, sideB, sideA, f18, f1c, f20;
    F32 radius; F32 f28; F32 f2c; S32 f30; char pad34[0x40 - 0x34];
    F32 f40; U8 state; char pad45[3]; GP(Body) body;
    Vec3f anchor;                        // +0x4c, on the body
    M33 frame;                           // +0x58, on the body
    Vec3f grip; Vec3f gripLocal; F32 speed; F32 angle; F32 hold; F32 fa0; char pada4[4];
    S32 fa8; S32 fac; Vec3f force; GP(Surface) surface; S32 part; GP(Surface) hitSurface; S32 hitPart;
    Vec3f hitVel;                        // +0xcc
    Vec3f hitPos;                        // +0xd8
    Vec3f hitNormal;                     // +0xe4
    Vec3f local;                         // +0xf0
    char padfc[0x108 - 0xfc];
    Vec3f worldAnchor;                   // +0x108
    M33 worldFrame;                      // +0x114
    S32 f138; F32 length;                // +0x13c
    F32 f140, f144, f148, f14c, f150, f154, f158; S32 driven; F32 torque; F32 drag;
    M33 rot;                             // +0x168
    Vec3f v18c; Vec3f v198; Vec3f v1a4; Vec3f v1b0; Vec3f v1bc; F32 side;
};
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline float Gain(float a, float b, float c, float v) { return c / fn_8018CF54(a + b * v * v); }
// Set up the tether frame of the tongue grab: a basis (target direction v, perpendicular n and v x n) in p+0x168,
// the grab points in that basis (p+0x18c, +0x198, +0x1a4), a ratio (p+0x1c8) and the four spring gain terms
// (p+0x1b0, +0x1b8, +0x1bc, +0x1c4). The zero components are multiplied for real, as in the original.
extern "C" void fn_800EC6F0(Wheel* w)
{
    Vec3f n = w->worldFrame * w->hitNormal;
    Vec3f fwd(0.0f, -n.Ref().z, n.Ref().y);
    Norm(fwd);
    w->rot.SetCols(Cross(n, fwd), n, fwd);
    Body* b = w->body;
    Vec3f& hub = w->v18c;
    hub = w->frame * (b->rot * (b->vel - w->hitVel) + Cross(b->spin, w->local)) * w->rot;
    w->side = hub.z / w->radius;
    w->v198 = w->worldFrame * (w->grip - w->hitPos) * w->rot;
    w->v1a4.Set(0.0f, w->length - w->rest, 0.0f);
    w->v1a4 = w->v1a4 * w->rot;
    Vec3f& g = w->v1b0;
    g.x = w->sideA / fn_8018CF54(w->sideB * w->rot.m[3] * w->rot.m[3] + w->sideC);
    g.z = w->sideA / fn_8018CF54(w->sideB * w->rot.m[5] * w->rot.m[5] + w->sideC);
    Vec3f& h = w->v1bc;
    h.x = w->f20 / fn_8018CF54(w->f1c * w->rot.m[3] * w->rot.m[3] + w->f18);
    h.z = w->f20 / fn_8018CF54(w->f1c * w->rot.m[5] * w->rot.m[5] + w->f18);
}

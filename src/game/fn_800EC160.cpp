#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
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
struct Tyre { F32 v[5]; };               // tyre values on a surface material
// What a wheel can stand on.
struct Surface {
    VS6(a)
    virtual Vec3f ToWorld(const Vec3f* p);     // slot 6 
    virtual Vec3f S7(const Vec3f* p);
    virtual Vec3f VelocityAt(const Vec3f* p);
    VS2(b)
    virtual char* Material(const Vec3f& p, const Vec3f& dir, int arg);
};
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
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Refresh the world-space cache of the attachment p: position +0x108, frame +0x114, plane hit
// parameter +0x13c (when flag 4 of +0x44 is set), points +0xf0/+0xd8 and the end point +0xcc.
extern "C" void fn_800EC160(Wheel* w)
{
    w->worldAnchor = w->body->pos + w->anchor * w->body->rot;
    w->worldFrame = w->frame * w->body->rot;
    if (w->state & 4) {
        Vec3f axis;
        axis = w->worldFrame.Row1();
        w->length = Dot(w->hitPos - w->worldAnchor, w->hitNormal) / Dot(axis, w->hitNormal);
    }
    Vec3f axis;
    axis = w->frame.Row1();
    w->local = axis * w->length + w->anchor;
    w->hitPos = w->local * w->body->rot + w->body->pos;
    if (w->surface) w->hitVel = w->surface->VelocityAt(&w->hitPos);
    else Zero(w->hitVel);
}

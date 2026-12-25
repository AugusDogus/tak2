// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
extern "C" {
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
struct V3 {
    F32 x, y, z;
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct M33 {
    F32 m[9];
    void SetEuler(const V3& a)
    {
        float x = a.x;
        float sa = fn_8018D424(x), ca = fn_8018D25C(x);
        float y = a.y;
        float sb = fn_8018D424(y), cb = fn_8018D25C(y);
        float z = a.z;
        float sc = fn_8018D424(z), cc = fn_8018D25C(z);
        m[0] = cb * cc;
        m[1] = sc;
        m[2] = -sb * cc;
        m[3] = -ca * cb * sc + sa * sb;
        m[4] = ca * cc;
        m[5] = ca * sb * sc + sa * cb;
        m[6] = sa * cb * sc + ca * sb;
        m[7] = -sa * cc;
        m[8] = -sa * sb * sc + ca * cb;
    }
};
struct Body {
    char pad0[0x34];
    V3 angles;                           // +0x34
    M33 rot;
    V3 vel, spin;                        // +0x64
    char pad7c[0x36c - 0x7c];
    F32 heading;                         // +0x36c
};
struct Ride {
    GP(Body) body;
    char pad4[0xce0 - 4];
    F32 mce0;
};
// Resets the float (owner of s) to the origin: position (+0x34) zero, orientation (+0x40) rebuilt from the (now
// zero) Euler angles at +0x34 (i.e. identity), velocities (+0x64, +0x70), heading (+0x36c) and the state's
// +0xce0 cleared.
extern "C" void fn_8016B6F4(Ride* s)
{
    s->body->angles.Zero();
    Body* b = s->body;
    b->rot.SetEuler(b->angles);
    s->body->vel.Zero();
    s->body->spin.Zero();
    s->body->heading = 0.0f;
    s->mce0 = 0.0f;
}

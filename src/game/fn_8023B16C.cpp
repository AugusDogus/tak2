#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" F32 lbl_80406F88;   // degrees -> radians
// 3x3 rotation: Set(M4), SetRotX/Y/Z, Mul, RotateY/RotateZ on a member matrix (s->obj->rot.RotateY(a)), proved by fn_80284508.
// Needs port/types.h, struct M4 { F32 m[4][4]; }, fn_8018D424 (sinf), fn_8018D25C (cosf).
extern "C" float fn_8018D424(float);   // sinf
extern "C" float fn_8018D25C(float);   // cosf
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    // *this = *this * r
    void Mul(const M33& r)
    {
        PORT_TEMP0(M33, t);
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
    M33& Ref() { return *this; }   // writes the rotation through a pointer, as the original does
    // *this = *this * rotation about Y / Z
    void RotateX(float a)
    {
        M33 t;
        t.Ref().SetRotX(a);
        Mul(t);
    }
    void RotateY(float a)
    {
        M33 t;
        t.Ref().SetRotY(a);
        Mul(t);
    }
    void RotateZ(float a)
    {
        M33 t;
        t.Ref().SetRotZ(a);
        Mul(t);
    }
};
struct Base { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void Moved(); VS2(d) virtual void Stopped(); };
struct Obj : Base {
    Vec3f pos;
    M33 rot;
    Vec3f vel, spin;
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Rad(float deg) { return deg * lbl_80406F88; }
// Places the object: position, rotation Z, X, Y from Euler angles in degrees, no motion.
extern "C" void fn_8023B16C(Obj* o, const Vec3f* pos, const Vec3f* e)
{
    o->pos = *pos;
    o->rot.SetRotZ(Rad(e->z));
    o->rot.RotateX(Rad(-e->x));
    o->rot.RotateY(Rad(e->y));
    Zero(o->vel);
    Zero(o->spin);
    o->Moved();
    o->Stopped();
}

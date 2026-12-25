#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Collision shape of an object: local box, rotation, centre; entity with the body (virtual Get, slot 14) at +0x190.
struct Shape {
    S32 kind;
    Vec3f lo, hi;            // +4, +0x10
    F32 radius;
    GP(Mtx33) rot;           // +0x20
    GP(Vec3f) pos;           // +0x24
};
struct Body { VS8(a) VS6(b) virtual Shape* GetShape(); };   // slot 14
struct Entity {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    char p70[0x190 - 0x70];
};
struct Obj : Entity, Body {};
extern "C" {
extern F32 lbl_80406F68;                 // pi
float atan2f(float, float);         // atan2f
float cosf(float);                // cosf
float sinf(float);                // sinf
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
struct M33 : Mtx33 {
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = sinf(a), c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
};
// Launch object `b` relative to `a`: its velocity (+0x64) becomes (0, 3, -10) turned about the vertical axis
// by the heading from b's shape position to a.
extern "C" void fn_800ACFC4(Obj* a, Obj* b)
{
    Vec3f v, d;
    M33 m;
    m.SetIdentity();
    d = a->pos - *b->GetShape()->pos;
    m.SetRotY(Atan2(d.x, d.z));
    v.Set(0.0f, 3.0f, -10.0f);
    d = v * m;
    b->vel = d;
}

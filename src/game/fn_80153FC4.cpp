#include "port/types.h"
#include "math/vec.h"
extern "C" {
float cosf(float);                // cos
float sinf(float);                // sin
}
struct M33 : Mtx33 {
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotY(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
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
    M33& Ref() { return *this; }
    void RotateY(float a)
    {
        M33 t;
        t.Ref().SetRotY(a);
        Mul(t);
    }
};
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    M33 rot;                             // +0x40
    char p64[0x308];
    F32 yaw;                             // +0x36c
};
struct Swing {
    char p0[0x488];
    F32 roll;                            // +0x488
};
struct Hang {
    GP(Actor) pl;
    S32 f4;
    U32 flags;                           // +0x08: 0x40000000 = facing along the axis
    GP(Swing) swing;                     // +0x0c
    char p10[0x38];
    Vec3f grip;                          // +0x48: attach point
};
extern "C" {
Vec3f* fn_800AE47C(Swing*, float);       // attach point of the swing object
}
// Player hanging from a swinging object (s+0xc): the player's matrix is the swing roll (object angle +0x488, sign by
// bit 0x40000000 of s+8) followed by the player's yaw, and the player hangs 0.75 below the attach point (kept at
// s+0x48) in that frame.
extern "C" void fn_80153FC4(Hang* s, float t)
{
    if (!s->swing) return;
    s->grip = *fn_800AE47C(s->swing, t);
    float roll = s->swing->roll;
    if (!(s->flags & 0x40000000)) roll = -roll;
    s->pl->rot.SetRotZ(roll);
    s->pl->rot.RotateY(s->pl->yaw);
    static Vec3f hang(0.0f, -0.75f, 0.0f);
    s->pl->pos = s->grip + hang * s->pl->rot;
}

#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
float cosf(float);                // cosf
float sinf(float);                // sinf
}
struct M33 : Mtx33 {
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void Mul(const M33& b)
    {
        M33 t;
        t.m[0] = m[0] * b.m[0] + m[1] * b.m[3] + m[2] * b.m[6];
        t.m[1] = m[0] * b.m[1] + m[1] * b.m[4] + m[2] * b.m[7];
        t.m[2] = m[0] * b.m[2] + m[1] * b.m[5] + m[2] * b.m[8];
        t.m[3] = m[3] * b.m[0] + m[4] * b.m[3] + m[5] * b.m[6];
        t.m[4] = m[3] * b.m[1] + m[4] * b.m[4] + m[5] * b.m[7];
        t.m[5] = m[3] * b.m[2] + m[4] * b.m[5] + m[5] * b.m[8];
        t.m[6] = m[6] * b.m[0] + m[7] * b.m[3] + m[8] * b.m[6];
        t.m[7] = m[6] * b.m[1] + m[7] * b.m[4] + m[8] * b.m[7];
        t.m[8] = m[6] * b.m[2] + m[7] * b.m[5] + m[8] * b.m[8];
        *this = t;
    }
};
struct Body { char pad[0x30]; VS8(a) VS8(b) VS4(c) virtual void Moved(); };
struct Player {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    M33 rot;                             // +0x40
    char p64[0x2e8];
    Vec3f anchor;                        // +0x34c
    Vec3f seat;                          // +0x358
    char p364[8];
    F32 yaw;                             // +0x36c
    void Place() { pos = anchor - seat * rot; }
    void Moved() { ((Body*)this)->Moved(); }
};
struct Ride { GP(Player) pl; char p4[0x588]; F32 pitch; };
// Player state: swing by `ang` about the grip. The player's matrix is pitch(ang) about x followed by the yaw
// (pl+0x36c), and the player is placed so that its grip offset (pl+0x358, body space) stays on the grip point
// (pl+0x34c); then the body's virtual slot 20.
extern "C" void fn_8014C46C(Ride* s, float ang)
{
    s->pitch = ang;
    s->pl->rot.SetRotX(ang);
    {
        M33& m = s->pl->rot;
        M33 t;
        M33& r = t;
        r.SetRotY(s->pl->yaw);
        m.Mul(r);
    }
    s->pl->Place();
    s->pl->Moved();
}

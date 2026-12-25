// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=-1.2 PPC_POKE=a1+0=0x92600000,0x9260036c=0x401bfc4c,0x9260034c=0x3fad8e2d,0x92600350=0xbf34d266,0x92600354=0x3ec498eb,0x92600358=0x3f4635af,0x9260035c=0xbfcd9151,0x92600360=0x4032904e
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_POKE=a1+0=0x92600000,0x9260036c=0xc00cafd7,0x9260034c=0x401df614,0x92600350=0xc01aed32,0x92600354=0xbf39b3cd,0x92600358=0x3fbd680e,0x9260035c=0xbfbf2de3,0x92600360=0xbea33745
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0xc0264291,0x9260034c=0xbf4efc19,0x92600350=0xbf9dd76a,0x92600354=0xbf60eac1,0x92600358=0x4022279b,0x9260035c=0x3fff0766,0x92600360=0x3fe3b76d
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0x401a1ea6,0x9260034c=0xbe9d3218,0x92600350=0xc0030cc7,0x92600354=0x3eeaeed8,0x92600358=0x4033015c,0x9260035c=0xbe0256ba,0x92600360=0x4037e308
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0xbf252dd7,0x9260034c=0xbf504200,0x92600350=0x3f4fce3c,0x92600354=0xbe34f78a,0x92600358=0x3ec6c5b2,0x9260035c=0x3fcbdc2b,0x92600360=0x400942df
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0x3fd68f31,0x9260034c=0xbfdd88d8,0x92600350=0xc030566f,0x92600354=0x40218b55,0x92600358=0xc02a3993,0x9260035c=0xbf9f5eb5,0x92600360=0xbfacb5ae
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0xc01400fa,0x9260034c=0xbf363ae0,0x92600350=0x3f0878bb,0x92600354=0xc01a16d9,0x92600358=0xbf9eb55d,0x9260035c=0x3f95c568,0x92600360=0xbf71d20e
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0x3fc2cb91,0x9260034c=0xbf413c80,0x92600350=0xc0328ab9,0x92600354=0xbf523dd0,0x92600358=0x3f35422a,0x9260035c=0xc000aef0,0x92600360=0x3f85ddf1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0xbff62e90,0x9260034c=0xbf7444ec,0x92600350=0xbfba3c66,0x92600354=0x3ffeb828,0x92600358=0xbf52ce9a,0x9260035c=0x3e03e415,0x92600360=0xc02dd38e
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0x402c9854,0x9260034c=0x3fb0f01b,0x92600350=0x3f8fd439,0x92600354=0x3f5be6ed,0x92600358=0x403162db,0x9260035c=0xbfdf4f1b,0x92600360=0x40033156
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
float fn_8018D25C(float);                // cosf
float fn_8018D424(float);                // sinf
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

// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100040=0x3e7bb3e2,0x92100044=0x3ef79702,0x92100048=0x3f17239c,0x9210004c=0x3f6288d8,0x92100050=0x3ef5a7f9,0x92100054=0x3f583afb,0x92100058=0xbf71263a,0x9210005c=0xbd8ccf42,0x92100060=0x3f62ffa7,0x92000a64=0x425685fb,0x92000a68=0x431052fd,0x92000a6c=0xc30b3ef0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100040=0xbd7d62e9,0x92100044=0xbf01c135,0x92100048=0x3db33e96,0x9210004c=0x3e176e7a,0x92100050=0xbf794919,0x92100054=0xbf1108cb,0x92100058=0xbee1cf60,0x9210005c=0x3f552b38,0x92100060=0x3f080d2b,0x92000a64=0xc2f515c0,0x92000a68=0x42d5f222,0x92000a6c=0xc3020b32
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100040=0x3e708af2,0x92100044=0xbf3f2147,0x92100048=0xbf7f175e,0x9210004c=0x3f3e28c3,0x92100050=0xbf14c222,0x92100054=0xbf11ac74,0x92100058=0x3f76ffe6,0x9210005c=0x3f3eac3b,0x92100060=0xbed7c063,0x92000a64=0x432621d0,0x92000a68=0x4161ed5c,0x92000a6c=0x428009b7
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100040=0xbf172724,0x92100044=0x3f61c79b,0x92100048=0x3ec337a4,0x9210004c=0x3f6ee184,0x92100050=0x3f499882,0x92100054=0xbece0a48,0x92100058=0xbe8e243a,0x9210005c=0xbf2b07cf,0x92100060=0xbf35668f,0x92000a64=0xc31c8cb9,0x92000a68=0xc28f057e,0x92000a6c=0x42147a78
// ppcdiff-plain: off raw-bit inputs reach ~1e37 where the fused/unfused multiply-adds differ by 1 ulp and PPC_EXACTINT compares such magnitudes exactly; the moderate-value runs are exact to 1e-5
#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" {
extern const F32 lbl_80406F88;           // degrees to radians
float fn_8018D424(float x);              // sinf
float fn_8018D25C(float x);              // cosf
int fn_8000FBA0(M4*, const M4*);         // out a1=16 in a2=16   out-of-line copy of operator=
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    void SetTranslate(const Vec3f& p)
    {
        float x = p.x, y = p.y, z = p.z;
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void Set(const Mtx33& r)
    {
        m[0][0] = r.m[0]; m[0][1] = r.m[1]; m[0][2] = r.m[2]; m[0][3] = 0.0f;
        m[1][0] = r.m[3]; m[1][1] = r.m[4]; m[1][2] = r.m[5]; m[1][3] = 0.0f;
        m[2][0] = r.m[6]; m[2][1] = r.m[7]; m[2][2] = r.m[8]; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
struct Player { char pad0[0x40]; Mtx33 rot; };
struct Tracker { S32 state; GP(void) anim; Vec3f ang; };   // +8 degrees
struct Ride {
    GP(Player) player;
    char pad4[0xa5c - 4];
    Tracker tracker;                     // +0xa5c
};
static inline void SetRad(Vec3f& d, const Vec3f& a) { d.Set(a.x * lbl_80406F88, a.y * lbl_80406F88, a.z * lbl_80406F88); }
// out: the orientation of the player (3x3 at +0x40, no translation) turned by the euler angles of the trick tracker
// (degrees): about X, then Z, then Y, each applied to the rows from the left.
extern "C" void fn_80170A74(Ride* s, M4* out)
{
    PORT_TEMP0(Vec3f, a);
    SetRad(a, s->tracker.ang);
    out->Set(s->player->rot);
    { PORT_TEMP0(M4, r); r.SetRotX(a.x); *out = r * *out; }
    { PORT_TEMP0(M4, r); r.SetRotZ(Z(a)); *out = r * *out; }
    { PORT_TEMP0(M4, r); r.SetRotY(Y(a)); *out = r * *out; }
}

// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=0x80404000=0,0x926000dc=0,0x803D5278=0x3c888889
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=0x80404000=0,0x926000dc=1,0x803D5278=0x3c888889
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Pad {
    char pad[0x9c];
    F32 rx, ry, pa4, trigger;
    char pac[0x30];
    S32 present;
    float Rx() const { return present ? (float)rx : 0.0f; }
    float Ry() const { return present ? (float)ry : 0.0f; }
    float Trigger() const { return present ? (float)trigger : 0.0f; }
};
struct Pads {
    VS8(a) VS2(b)
    virtual Pad* Get(int i);             // slot 10
};
extern "C" {
extern GP(Pads) lbl_804055C4;            // pad manager
extern F32 lbl_803D5278[];               // frame time
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
void fn_8021428C(Vec3f* eye, Vec3f* at, Vec3f* up, void* out);   // look-at; in a1=3 a2=3 a3=3
}
struct M33 : Mtx33 {
    void SetRotY(float a) {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0] = c;    m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s;    m[7] = 0.0f; m[8] = c;
    }
    void SetRotX(float a) {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c;    m[5] = s;
        m[6] = 0.0f; m[7] = -s;   m[8] = c;
    }
    M33() {}
    M33& operator=(const M33& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
    void Mul(const M33& b) {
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
        *this = r;
    }
};
struct Cam { char pad[0x10]; Vec3f eye, dir; };
// Free camera driven by pad 0: the right stick turns the view direction by yaw and pitch steps, the trigger
// axis moves the eye along it (4 units per second at full deflection), then the look-at is set.
extern "C" void fn_80100A30(Cam* c, void* out)
{
    float dt = lbl_803D5278[0];
    Pad* pad = lbl_804055C4->Get(0);
    float x = pad->Rx();
    float y = pad->Ry();
    float move = pad->Trigger();
    M33 m;
    M33& M = m;
    M.SetRotY(-x * dt);
    {
        M33 t;
        M33& T = t;
        T.SetRotX(y * dt);
        M.Mul(T);
    }
    c->dir = c->dir * m;
    float speed = dt * 4.0f;
    c->eye += c->dir * (move * speed);
    PORT_TEMP(Vec3f, at)(c->eye + c->dir);
    PORT_TEMP(Vec3f, up)(0.0f, 1.0f, 0.0f);
    fn_8021428C(&c->eye, &at, &up, out);
}

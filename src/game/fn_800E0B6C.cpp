// ppcdiff-run: PPC_ARGS=f1=0.5,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100020=0x3f800000,0x92100010=0x40000000
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100020=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.5,f2=2.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100020=0x3f800000,a1+0x34=0x3f800000,a1+0x38=0,a1+0x3c=0x40000000,a2+0x34=0x3f800000,a2+0x38=0,a2+0x3c=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.5,f2=0.0 PPC_POKE=a1+0x9a8=0x92100000,0x92100020=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[16];
    // Point taken into the frame of the matrix (rows are the axes, the last row is the origin).
    void ToLocal(Vec3f& r, const Vec3f& v) const {
        float x = v.x - m[12], y = v.y - m[13], z = v.z - m[14];
        r.Set(x * m[0] + y * m[1] + z * m[2],
              x * m[4] + y * m[5] + z * m[6],
              x * m[8] + y * m[9] + z * m[10]);
    }
};
struct Config {
    char p0[0x10];
    F32 fleeSpeed;        // 0x10
    char p14[0x20 - 0x14];
    F32 range;            // 0x20
    char p24[0x2c - 0x24];
    F32 chaseSpeed;       // 0x2c
};
struct Body {
    char p0[0x34];
    Vec3f pos;            // 0x34
    const Vec3f& Pos() const { return pos; }
    char p40[0x88c - 0x40];
    M4 frame;             // 0x88c, last row is the velocity
    const M4& Frame() const { return frame; }
    char p8cc[0x8d8 - 0x8cc];
    Vec3f impulse;        // 0x8d8
    char p8e4[0x9a8 - 0x8e4];
    GP(Config) cfg;       // 0x9a8
};
// Steering push of a vehicle-like body (p) away from `tgt` when nearer than its config distance (p+0x9a8 -> +0x20):
// sibling of fn_800E0874 with the full 3D direction from the target to the body and the config speed +0x10.
extern "C" void fn_800E0B6C(Body* p, Body* t, float dist, float mass)
{
    if (dist >= p->cfg->range) return;
    Vec3f d = p->Pos() - t->Pos();
    d.Normalize();
    Vec3f l;
    Vec3f want = d * p->cfg->fleeSpeed;
    p->Frame().ToLocal(l, want);
    p->impulse += l * 0.03333f * (1.0f / mass);
}

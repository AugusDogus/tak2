#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Kind { char pad[0x3c]; F32 lift; };
// Column form: M * v.
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct Body {
    char pad0[0x1f8]; Mtx33 inv; char pad21c[0x30c - 0x21c]; Vec3f force; Vec3f torque;
    void AddForce(const Vec3f& f) { force += MulCol(inv, f); }
    void AddTorque(const Vec3f& t) { torque += MulCol(inv, t); }
};
extern "C" void fn_801AF0B8(char*);
// Physics step: base update, then accumulate the kind's lift (scaled, rotated into the world) into the
// force at +0x30c and the scaled velocity into the torque/drag at +0x318 (owns its literals).
extern "C" void fn_800843D8(char* o)
{
    fn_801AF0B8(o);
    Kind* k = *F(GP(Kind)*, o, 0x34c);
    if (k && k->lift != 0.0f) {
        Vec3f v(0.0f, k->lift, 0.0f);
        ((Body*)o)->AddForce(MulCol(F(Mtx33, o, 0x40), v * F(float, o, 0x19c)));
    }
    Vec3f v = F(Vec3f, o, 0x70) * -0.95f;
    ((Body*)o)->AddTorque(v);
}
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92600000,0x92600000=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92600000,0x92600000=0x92610000,0x9261003c=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92600000,0x92600000=0x92610000,0x9261003c=0x40000000,a1+0x19c=0x3f000000 PPC_SEEDSTUB=1

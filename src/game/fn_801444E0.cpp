// ppcdiff-run: --sane PPC_RET=fn_802005CC=0
// ppcdiff-run: --sane PPC_RET=fn_802005CC=3 PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000414=4,a1+0xc0=2,0x92000418=0x92100000
// ppcdiff-run: --sane PPC_RET=fn_802005CC=3 PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000414=4,a1+0xc0=3,0x92000418=0x92100000
// ppcdiff-run: --sane PPC_RET=fn_802005CC=3 PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000414=4,a1+0xc0=0,0x92000418=0x92100000
// ppcdiff-run: --sane PPC_RET=fn_802005CC=2 PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000414=9,a1+0xc0=1,0x92000418=0x92100000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
int fn_802005CC(char*, float*, float*, float*, float);   // in a2=3 out a3=3 a4=3   nearest path segment
}
// A product rounded on its own, as the original computes the squares (matters for denormal inputs).
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Attaches the follower (s; owner at +0) to a path at the point nearest to its probe (offset +0x1c turned by the
// owner's matrix, plus the owner's position; search radius +0x28). A hit on the last segment beyond the allowed
// one (+0xc0) is moved back to that segment's end. Stores the segment (+0x64, +0x68), the path (+0x78) and the
// distance along the segment (+0x70); returns 0 when no segment was found.
extern "C" int fn_801444E0(char* s, char* path)
{
    char* own = F(GP(char), s, 0);
    F32* v = (F32*)(s + 0x1c);
    F32* m = (F32*)(own + 0x40);
    PORT_TEMP0(Vec3f, p);
    PORT_TEMP0(Vec3f, near);
    F32 frac[3];
    p.x = v[2] * m[6] + (v[0] * m[0] + v[1] * m[3]) + F(F32, own, 0x34);
    p.y = v[2] * m[7] + (v[0] * m[1] + v[1] * m[4]) + F(F32, own, 0x38);
    p.z = v[2] * m[8] + (v[0] * m[2] + v[1] * m[5]) + F(F32, own, 0x3c);
    S32 seg = fn_802005CC(path, &p.x, &near.x, frac, F(F32, s, 0x28));
    if (seg == F(S32, path, 0x414) - 1 && seg > F(S32, s, 0xc0)) {
        seg = F(S32, s, 0xc0);
        frac[0] = 1.0f;
    }
    if (seg == 0) return 0;
    F(S16, s, 0x64) = (S16)seg;
    F(GP(char), s, 0x78) = path;
    S32 i = (S16)seg;
    char* pts = F(GP(char), path, 0x418);
    F32* a = (F32*)(pts + (i - 1) * 0x34 + 0x28);
    F32* b = (F32*)(pts + i * 0x34 + 0x28);
    float dx = b[0] - a[0], dy = b[1] - a[1], dz = b[2] - a[2];
    float len = fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
    F(S32, s, 0x68) = F(S16, s, 0x64);
    F(F32, s, 0x70) = frac[0] * len;
    return 1;
}

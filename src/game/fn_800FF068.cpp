#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Target {
    char pad[0x30];
    VS8(a) VS2(b)
    virtual Vec3f* Focus();              // slot 10
};
extern "C" {
extern const float lbl_80406F8C;         // 180 / pi
int fn_800F647C(void*, F32* ang, float x, float z);            // out a2=1
void fn_800FCD7C(char*, Vec3f*, Vec3f*, int, float);            // in a2=3 a3=3 out a3=3
void fn_801B74A0(Vec3f*, Vec3f*, float, float);
}
static inline float Fabs(float x)
{
    unsigned b = *(unsigned*)&x & 0x7fffffffu;
    return *(float*)&b;
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// place the camera at heading `deg` / distance `dist` and test it; true while the placement is still blocked
static inline bool Blocked(char* c, Vec3f* eye, Vec3f* look, Vec3f* focus, float deg, float dist)
{
    fn_801B74A0(eye, look, deg, dist);
    fn_800FCD7C(c, focus, look, 2, 0.0f);
    return (F(U32, c, 0x14) & 2) != 0;
}
// Camera: find an unobstructed placement around the target. Tries the hinted heading (fn_800F647C) and then the
// target's own heading behind it at 100% / 70% / 50% distance, 45 degrees to either side, in front, 90 and 45 degrees
// in front; if everything is blocked, falls back to the hinted heading at -0.5.
extern "C" void fn_800FF068(char* c, Vec3f* eye, Vec3f* look)
{
    Vec3f* f = ((Target*)F(GP(char), c, 0x10))->Focus();
    PORT_TEMP(Vec3f, P)(f->x, f->y, f->z);
    P.y = P.y + F(F32, c, 0x14c);
    char* tgt = F(GP(char), c, 0x10);
    float deg = Mulf(F(F32, tgt, 0x36c), lbl_80406F8C);
    float h = F(S32, tgt, 0x5bdc) != 0 ? 0.25f : (float)F(F32, c, 0x104);
    look->y = P.y + h;
    float dist = Fabs(Mulf(F(F32, c, 0x144), 0.7f));
    F(U32, c, 0x14) = F(U32, c, 0x14) & ~0x04000000u;
    PORT_TEMP0(F32, hint);
    float back = -dist;
    if (fn_800F647C(c + 0x30, &hint, P.x, P.z) == 1) {
        if (!Blocked(c, eye, look, &P, hint, back))
            return;
        if (!Blocked(c, eye, look, &P, hint, Mulf(back, 0.7f)))
            return;
        if (!Blocked(c, eye, look, &P, hint, Mulf(back, 0.5f)))
            return;
    }
    if (!Blocked(c, eye, look, &P, deg, back))
        return;
    if (!Blocked(c, eye, look, &P, deg, Mulf(back, 0.7f)))
        return;
    if (!Blocked(c, eye, look, &P, deg, Mulf(back, 0.5f)))
        return;
    float right = deg + 45.0f;
    if (!Blocked(c, eye, look, &P, right, back))
        return;
    float left = deg - 45.0f;
    if (!Blocked(c, eye, look, &P, left, back))
        return;
    if (!Blocked(c, eye, look, &P, deg, dist))
        return;
    if (!Blocked(c, eye, look, &P, deg + 90.0f, dist))
        return;
    if (!Blocked(c, eye, look, &P, deg - 90.0f, dist))
        return;
    if (!Blocked(c, eye, look, &P, right, dist))
        return;
    if (!Blocked(c, eye, look, &P, left, dist))
        return;
    fn_801B74A0(eye, look, hint, -0.5f);
    F(U32, c, 0x14) = F(U32, c, 0x14) & ~2u;
}
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x2,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x2,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x0,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x0,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x04000002,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x04000002,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x2,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x2,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x0,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x0,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x04000002,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x04000002,0x92615bdc=1

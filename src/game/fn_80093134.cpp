// ppcdiff: vfill=3 vstk=3
// ppcdiff-run: --sane PPC_POKE=a1+0x790=1,a1+0x7a0=1,a1+0x78c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x790=1,a1+0x7a0=1,a1+0x78c=1
// ppcdiff-run: --sane PPC_POKE=a1+0x790=1,a1+0x7a0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x790=0
// ppcdiff-run: --sane PPC_POKE=a1+0x790=1,a1+0x7a0=1,a1+0x78c=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_800863A8=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern float lbl_803D5278[];             // frame time
void fn_80084C54(char* o);
char* fn_800863A8(void*, int);
void fn_80093AB0(Vec3f* out, char* s);   // out a1=3
float fn_8018CF54(float);                // sqrt
void fn_801E5D58(void);
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
static inline float Fabs(float x)
{
    union { F32 f; U32 u; } v;
    v.f = x;
    v.u &= 0x7fffffff;
    return v.f;
}
static inline S32 Trunc(float f)
{
    if ((*(unsigned*)&f & 0x7fffffffu) > 0x7f800000u)
        return (S32)0x80000000;
    if (f >= 2147483648.0f)
        return 0x7fffffff;
    if (f <= -2147483648.0f)
        return (S32)0x80000000;
    return (S32)f;
}
struct Weapon {
    char pad[0x50];
    VS1(a)
    virtual void Fire(char* owner, S32 a, S32 b, Vec3f* dir, int ticks, S32* flag, Vec3f* target, float power, int normal);
};
// Fire step of a thrower (s): with a weapon in slot 1 of +0x5cc, a pending shot (+0x790) is prepared
// (fn_80084C54) and, when aimed (+0x7a0), given a direction: unit(target +0x794 - muzzle), or straight up when
// +0x78c is set; the target itself is passed unless the weapon data's +0x3c is ~0. The weapon's virtual slot 1 gets
// owner, +0x77c, +0x780, direction, frame time * 300 as ticks, the pending flag, target, power +0x788 and
// (+0x78c == 0). A pending shot is then cleared and +0x778 set to 0x6a.
extern "C" void fn_80093134(char* s)
{
    fn_801E5D58();
    char* w = fn_800863A8(s + 0x5cc, 1);
    if (w == 0) return;
    Vec3f* tgt = 0;
    Vec3f* dir = 0;
    PORT_TEMP0(Vec3f, d);
    if (F(S32, s, 0x790) != 0) {
        fn_80084C54(w);
        if (F(S32, s, 0x7a0) != 0) {
            PORT_TEMP0(Vec3f, q);
            fn_80093AB0(&q, s);
            d.x = F(F32, s, 0x794) - q.x;
            d.y = F(F32, s, 0x798) - q.y;
            d.z = F(F32, s, 0x79c) - q.z;
            float len = fn_8018CF54(d.x * d.x + d.y * d.y + d.z * d.z);
            if (!Tiny(len, 1.0f)) {
                float inv = 1.0f / len;
                d.x *= inv; d.y *= inv; d.z *= inv;
            }
            dir = &d;
            if (F(S32, s, 0x78c) != 0) {
                d.x = 0.0f; d.y = 1.0f; d.z = 0.0f;
            }
            if (!OLt(Fabs(F(F32, F(GP(char), w, 0), 0x3c)), 1e-07f)) tgt = (Vec3f*)(s + 0x794);
        }
    }
    int ticks = (S16)Trunc(lbl_803D5278[0] * 300.0f);
    ((Weapon*)w)->Fire(s, F(S32, s, 0x77c), F(S32, s, 0x780), dir, ticks, (S32*)(s + 0x790), tgt, F(F32, s, 0x788),
                       F(S32, s, 0x78c) == 0);
    if (F(S32, s, 0x790) != 0) {
        F(S32, s, 0x790) = 0;
        F(S32, s, 0x778) = 0x6a;
    }
}

// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x9210032c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x9210032c=4 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0;fn_800F65B0:a4+0=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x9210032c=6 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0x200
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x92100064=0,0x92100068=0,0x9210006c=0,0x9210032c=0
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,0x92100064=0,0x92100068=0,0x9210006c=0,0x9210032c=4 PPC_AFTER=fn_800F65B0:a4+0=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0x200
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff_c: frange=3 zeroish=fn_800F65B0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F88;       // degrees -> radians
extern GP(char) lbl_8040572C;
extern char lbl_803C60B0[];
Vec3f fn_8010C2E0(char*);   // out a1=3
void fn_800FC7D0(Vec3f*);   // in a1=3 out a1=3
void fn_800F65B0(char*, int, int, S32*);
void fn_800F647C(char*, F32*, float, float);   // in a2=1 out a2=1
void fn_802152D8(char*);
void* memset(void*, int, ...);
}
// Owner object (vptr at +0x30): slot 10 returns a pointer to its position.
struct Owner { char pad[0x30]; VS8(a) VS2(b) virtual Vec3f* s10(); };
static inline float Clamp2(float v, float m) {
    if (!(fabsf(v) <= m)) return v >= 0.0f ? m : -m;
    return v;
}

// Update the follow camera p (owner +0x10): choose focus/position (a,b), track the owner with a leash and
// write the new look-at position to out; flag != 0 also commits the pose.
extern "C" void fn_800FA600(char* p, Vec3f* out, float dt, int flag) {
    char* o = F(GP(char), p, 0x10);
    char* st = F(GP(char), o, 0x80);
    Vec3f T = Vec3f(0.0f, 0.4205f, 0.0f);
    Vec3f A = fn_8010C2E0(o);
    Vec3f B = *((Owner*)o)->s10();
    Vec3f C = F(Vec3f, F(GP(char), p, 0x10), 0x64);
    fn_800FC7D0(&C);
    int m = F(S32, F(GP(char), p, 0x10), 0x32c);
    F(S32, p, 0x140) = 0;
    fn_800F65B0(p, m, F(S32, F(GP(char), p, 0x10) + 0x40c, m * 4), (S32*)(p + 0x140));
    int cap = 0;
    if (C.x == 0.0f && C.y == 0.0f && C.z == 0.0f && !(F(U32, st, 0x104) & 0x200)
        && !(m == 4 && F(S32, p, 0x140) == 0) && m != 6 && m != 2 && m != 5 && flag == 0) {
        cap = 1;
    }
    if (cap) {
        A = F(Vec3f, p, 0x7c);
        B = F(Vec3f, p, 0x70);
    } else {
        F(Vec3f, p, 0x7c) = A;
        F(Vec3f, p, 0x70) = B;
    }
    Vec3f D = A - B;
    if ((F(U32, st, 0x104) & 0x200) && flag == 0) {
        Vec3f E = F(Vec3f, F(GP(char), p, 0x10), 0x1d0) + T;
        float s2 = dt + dt;
        E.y = E.y + F(F32, p, 0x14c);
        Vec3f Fv = E - F(Vec3f, p, 0x3c);
        float ox = F(F32, p, 0x3c), oy = F(F32, p, 0x40), oz = F(F32, p, 0x44);
        out->y = oy + (Fv.y > s2 ? s2 : (float)Fv.y);
        out->x = ox + Clamp2(Fv.x, s2);
        out->z = oz + Clamp2(Fv.z, s2);
    } else {
        *out = B;
        out->y = out->y + F(F32, p, 0x14c);
    }
    if (flag != 0) {
        F(Vec3f, p, 0x3c) = *((Owner*)F(GP(char), p, 0x10))->s10();
        F(F32, p, 0x40) = F(F32, p, 0x40) + F(F32, p, 0x14c);
        float ang = F(F32, p, 0x28);
        fn_800F647C(p + 0x30, &ang, out->x, out->z);
        F(F32, p, 0x28) = ang;
        F(F32, p, 0x174) = ang * lbl_80406F88;
        F(Vec3f, p, 0x48) = F(Vec3f, p, 0x3c);
        fn_802152D8(lbl_8040572C);
        Vec3f* g = ((Owner*)F(GP(char), p, 0x10))->s10();
        F(Vec3f, p, 0x7c) = *g;
        F(Vec3f, p, 0x70) = F(Vec3f, p, 0x7c);
        memset(lbl_803C60B0, 0, 0x320);
        F(F32, p, 0xec) = 16.0f;
        F(F32, p, 0xf4) = 20.0f;
    }
}

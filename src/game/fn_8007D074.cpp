#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80405778;               // actor list (+0x20 first node)
extern F32 lbl_803D5280;               // game time
extern TypeId lbl_803C5E3C[], lbl_803C5D1C[];
extern char lbl_80354A8C[];              // "controlActor"
int fn_802ABAD4(char*, int, char*);      // model int property
int fn_8020CAE0(int);                    // random index below n
}
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
// Column form: M * v.
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline Vec3f Unit(const Vec3f& v) { Vec3f r = v; r *= 1.0f / r.Length(); return r; }

// Homing missile, armed 0.3s after launch: pick a target if none (missiles fired by player 1's
// controller pick a random enemy of type 0x23/0x25, else player 2; others chase player 1), then
// steer toward it (aim point +0x27c for actors) with strength 50 (25 on level type 0x16, where
// the steering keeps its vertical part) and damp the velocity direction (-25 / -12.5), through
// the orientation and body matrices into the force (+0x30c); the light (+0x420) follows.
extern "C" void fn_8007D074(char* o)
{
    if (F(int, o, 0x44c)) return;
    if (F(float, o, 0x364) + 0.3f > lbl_803D5280) return;
    char* t = F(char*, o, 0x3dc);
    if (!t) {
        Globals* g = (Globals*)lbl_80404F64;
        if (fn_802ABAD4(F(char*, F(char*, o, 0x374), 0x80), 3, lbl_80354A8C) == (int)g->Get(0)) {
            char* found[3];   // the original has room for three (no bound check)
            int n = 0;
            GP(char)* list = (GP(char)*)lbl_80405778;
            for (char* nd = list[8]; nd; nd = nd ? F(char*, nd, 0x14) : list[8]) {
                char* a = F(char*, nd, 0);
                if (IsType(a, lbl_803C5E3C) && (F(int, a, 0x1fc) == 0x25 || F(int, a, 0x1fc) == 0x23))
                    found[n++] = a;
            }
            if (n > 0) t = found[fn_8020CAE0(n)];
            else t = ((Globals*)lbl_80404F64)->Get(1);
        } else {
            t = g->Get(0);
        }
        F(char*, o, 0x3dc) = t;
        t = F(char*, o, 0x3dc);
        if (!t) goto light;
    }
    {
        float push = 50.0f, damp = -25.0f;
        if (F(int, F(char*, lbl_80404F64, 0x3a0), 4) == 0x16) {
            damp *= 0.5f;
            push *= 0.5f;
        }
        Vec3f d;
        if (IsType(t, lbl_803C5D1C)) {
            Vec3f ap = F(Vec3f, t, 0x27c);
            d = ap - F(Vec3f, o, 0x34);
        }
        else d = F(Vec3f, t, 0x34) - F(Vec3f, o, 0x34);
        Vec3f a = Unit(d) * push;
        if (F(int, F(char*, lbl_80404F64, 0x3a0), 4) != 0x16) a.y = 0.0f;
        a = MulCol(F(Mtx33, o, 0x40), a);
        F(Vec3f, o, 0x30c) += MulCol(F(Mtx33, o, 0x1f8), a);
        Vec3f e = Unit(F(Vec3f, o, 0x64)) * damp;
        e = MulCol(F(Mtx33, o, 0x40), e);
        F(Vec3f, o, 0x30c) += MulCol(F(Mtx33, o, 0x1f8), e);
    }
light:
    if (F(char*, o, 0x420)) F(Vec3f, F(char*, o, 0x420), 0x10) = F(Vec3f, o, 0x34);
}
// ppcdiff-run: PPC_POKE=a1+0x44c=0,a1+0x364=0,0x803D5280=0x41200000,a1+0x3dc=0,0x80404F64=0x92400000,0x924003dc=0x92500000,0x924003e0=0x92510000,0x924003e4=2,0x924003a0=0x92410000,0x92410004=3,0x80405778=0x92800000,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E44=0x10000,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x803C5D24=0x10000,0x92800020=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0x92812000,0x92812000=0x92822000,0x92812014=0,0x92820000=0x1055,0x928201fc=0x25,0x92821000=0x1055,0x928211fc=0x23,0x92822000=0x1055,0x928221fc=0x24 PPC_RET=fn_802ABAD4=0x92500000,fn_8020CAE0=1
// ppcdiff-run: PPC_POKE=a1+0x44c=0,a1+0x364=0,0x803D5280=0x41200000,a1+0x3dc=0,0x80404F64=0x92400000,0x924003dc=0x92500000,0x924003e0=0x92510000,0x924003e4=2,0x924003a0=0x92410000,0x92410004=3,0x80405778=0x92800000,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E44=0x10000,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x803C5D24=0x10000,0x92800020=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0x92812000,0x92812000=0x92822000,0x92812014=0,0x92820000=0x1055,0x928201fc=0x25,0x92821000=0x1055,0x928211fc=0x23,0x92822000=0x1055,0x928221fc=0x24,a1+0x44c=0,a1+0x364=0,0x803D5280=0x41200000,a1+0x3dc=0 PPC_RET=fn_802ABAD4=0x92500000,fn_8020CAE0=0
// ppcdiff-run: PPC_POKE=a1+0x44c=0,a1+0x364=0,0x803D5280=0x41200000,a1+0x3dc=0,0x80404F64=0x92400000,0x924003dc=0x92500000,0x924003e0=0x92510000,0x924003e4=2,0x924003a0=0x92410000,0x92410004=3,0x80405778=0x92800000,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E44=0x10000,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x803C5D24=0x10000,0x92800020=0 PPC_RET=fn_802ABAD4=0x92500000
// ppcdiff-run: PPC_POKE=a1+0x44c=0,a1+0x364=0,0x803D5280=0x41200000,a1+0x3dc=0,0x80404F64=0x92400000,0x924003dc=0x92500000,0x924003e0=0x92510000,0x924003e4=2,0x924003a0=0x92410000,0x92410004=3,0x80405778=0x92800000,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E44=0x10000,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x803C5D24=0x10000,0x92800020=0,0x924003e4=1 PPC_RET=fn_802ABAD4=0x92500000
// ppcdiff-run: PPC_POKE=a1+0x44c=0,a1+0x364=0,0x803D5280=0x41200000,a1+0x3dc=0,0x80404F64=0x92400000,0x924003dc=0x92500000,0x924003e0=0x92510000,0x924003e4=2,0x924003a0=0x92410000,0x92410004=3,0x80405778=0x92800000,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E44=0x10000,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x803C5D24=0x10000,0x92800020=0 PPC_RET=fn_802ABAD4=7
// ppcdiff-run: PPC_POKE=a1+0x44c=0,a1+0x364=0,0x803D5280=0x41200000,a1+0x3dc=0,0x80404F64=0x92400000,0x924003dc=0x92500000,0x924003e0=0x92510000,0x924003e4=2,0x924003a0=0x92410000,0x92410004=3,0x80405778=0x92800000,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E44=0x10000,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x803C5D24=0x10000,0x92800020=0,0x924003e4=0 PPC_RET=fn_802ABAD4=7
// ppcdiff-run: PPC_POKE=a1+0x44c=0,a1+0x364=0,0x803D5280=0x41200000,a1+0x3dc=0,0x80404F64=0x92400000,0x924003dc=0x92500000,0x924003e0=0x92510000,0x924003e4=2,0x924003a0=0x92410000,0x92410004=3,0x80405778=0x92800000,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E44=0x10000,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x803C5D24=0x10000,a1+0x3dc=0x92900000,0x92900000=0x2055,0x92410004=0x16
// ppcdiff-run: PPC_POKE=a1+0x44c=0,a1+0x364=0,0x803D5280=0x41200000,a1+0x3dc=0,0x80404F64=0x92400000,0x924003dc=0x92500000,0x924003e0=0x92510000,0x924003e4=2,0x924003a0=0x92410000,0x92410004=3,0x80405778=0x92800000,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E44=0x10000,0x803C5D1C=0x2000,0x803C5D20=0xff00,0x803C5D24=0x10000,a1+0x3dc=0x92900000,0x92900000=0x3055,0x92410004=0x16,a1+0x420=0

// ppcdiff-plain: off the piece list at p+0x2b40 must end; random memory makes it endless
// ppcdiff-run: PPC_POKE=a1+0x2b40=0x92100000,0x92100014=0x92100100,0x92100114=0,0x92100000=0x92200000,0x92100100=0x92200100 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x2b40=0x92100000,0x92100014=0,0x92100000=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x2b40=0
// ppcdiff_c: frange=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#define VEC_ONE 1.0f
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F68;       // pi
extern GP(char) const lbl_80405778;
extern char lbl_8035DAA8[];     // "catapult_destroy"
void fn_801CDE2C(char*, int);   // out a1=2
float fn_801CDFCC(char*, float, float);
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
void fn_802760C4(char*, char*);   // out a2=3
char* fn_801BB8D8(int);
char* fn_800A08A0(char*, char*, Vec3f*, Mtx33*, Vec3f*, Vec3f*, int, int, float, float);   // in a2=3 a3=3 a4=9 a5=3 a6=3
void fn_80253E94(char*, char*);
}
static inline Mtx33 MulM(const Mtx33& a, const Mtx33& b) {
    Mtx33 r;
    r.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6];
    r.m[1] = a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7];
    r.m[2] = a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8];
    r.m[3] = a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6];
    r.m[4] = a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7];
    r.m[5] = a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8];
    r.m[6] = a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6];
    r.m[7] = a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7];
    r.m[8] = a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8];
    return r;
}
struct Holder { char pad[0xc]; virtual void s0(); virtual void s1(const char*); };
#define RND(a, b) fn_801CDFCC(rng, (a), (b))

// Spawn the debris pieces of the model p: one object per piece of the list at +0x2b40, placed with the
// matrix M and thrown with random speeds/spins (ranges lo..hi), `scale` size and `lift` extra height.
extern "C" void fn_800E7E38(char* p, Vec3f* pos, Vec3f* base, Mtx33* M, const char* name,
                            float lo, float hi, float lo2, float hi2, float scale, float lift) {
    PORT_TEMP0(S32, rngw[2]);
    PORT_TEMP0(S32, outw[3]);
    char* rng = (char*)rngw;
    fn_801CDE2C(rng, -1);
    fn_8028D774(name, pos, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    ((Holder*)F(GP(char), p, 0xa8))->s1(lbl_8035DAA8);
    for (char* node = F(GP(char), p, 0x2b40); node != 0; node = F(GP(char), node, 0x14)) {
        float speed = RND(lo, hi);
        char* n = F(GP(char), node, 0);
        Mtx33 B;
        B.m[0] = F(F32, n, 0x10); B.m[1] = F(F32, n, 0x14); B.m[2] = F(F32, n, 0x18);
        B.m[3] = F(F32, n, 0x20); B.m[4] = F(F32, n, 0x24); B.m[5] = F(F32, n, 0x28);
        B.m[6] = F(F32, n, 0x30); B.m[7] = F(F32, n, 0x34); B.m[8] = F(F32, n, 0x38);
        Vec3f D = Vec3f(F(F32, n, 0x40), F(F32, n, 0x44), F(F32, n, 0x48));
        D = D * *M;
        D = D * scale;
        D.y = D.y + lift;
        Vec3f G = D * RND(lo2, hi2);
        PORT_TEMP0(Vec3f, rot);
        rot.x = RND(-lbl_80406F68, lbl_80406F68);
        rot.y = RND(-lbl_80406F68, lbl_80406F68);
        rot.z = RND(-lbl_80406F68, lbl_80406F68);
        char* out = (char*)outw;
        fn_802760C4(F(GP(char), node, 0), out);
        char* mem = fn_801BB8D8(0x37c);
        Mtx33 P = MulM(B, *M);
        PORT_TEMP(Vec3f, Wp)(pos->x + D.x, pos->y + D.y, pos->z + D.z);
        PORT_TEMP(Vec3f, Vv)(base->x + G.x, base->y + G.y, base->z + G.z);
        PORT_TEMP0(Mtx33, Pc);
        Pc = P;
        char* obj = fn_800A08A0(mem, out, &Wp, &Pc, &Vv, &rot, 1, 1, 1.0f, speed);
        F(GP(char), node, 4) = obj;
        fn_80253E94((char*)lbl_80405778, obj);
    }
}

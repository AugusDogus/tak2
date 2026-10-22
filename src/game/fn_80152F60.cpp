#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80364130[];
#define VEC_ONE lbl_80364130[0]
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8036411C[];
extern F32 lbl_80364128[];
extern F32 lbl_8036412C[];
extern F32 lbl_80364134[];
extern F32 lbl_80364138[];
extern F32 lbl_8036413C[];
extern char lbl_8035B73C[];
extern GP(char) lbl_8040572C;
void fn_801C0BA4(void*, int, void*, float, float);   // x, y (f1/f2) pass through from our caller (protoscan PASS, 2026-10-07)
void fn_80153FC4(char*, float);
char* fn_8021467C(void*, int);
int fn_80293088(void*, void*, int, int, int, int, int, int, int);
void fn_800FE834(char*, float, int);
void fn_800FED0C(char*, int);
void fn_80154514(char*);
}
struct Ev { char pad[0xc]; VS4(a) virtual int s4(); };
#define V(o) F(Vec3f, p, o)

// Camera-follow state init: reset the orbit vectors from the target's two anchor points
// (+0x4a0/+0x4ac), normalise and scale them, then spawn the effect and register on the target.
extern "C" char* fn_80152F60(char* p, float x, float y) {
    fn_801C0BA4(lbl_8036411C, F(int, p, 0), p + 0x54, x, y);
    F(float, p, 0x18) = lbl_80364128[0];
    fn_80153FC4(p, lbl_8036412C[0]);
    {
        Vec3f* z = &F(Vec3f, F(char*, p, 0), 0x70);
        float k = lbl_8036412C[0];
        z->x = k; z->z = k; z->y = k;
    }
    char* c = F(char*, p, 0xc);
    {
        Vec3f d = F(Vec3f, c, 0x4ac) - F(Vec3f, c, 0x4a0);
        V(0x20) = d;
    }
    V(0x20).Normalize();
    V(0x20) *= lbl_80364134[0];
    F(unsigned, p, 8) &= 0x7fffffff;
    {
        char* o = F(char*, p, 0);
        Vec3f* n = &F(Vec3f, o, 0x64);
        float s = (V(0x20) * *n).Sum();
        Vec3f t = V(0x20) * s;
        t *= VEC_ONE / (V(0x20) * V(0x20)).Ref().Sum();
        *n = t;
    }
    if (F(int, F(char*, p, 0xc), 0x504) < 0) {
        float k = lbl_8036412C[0];
        V(0x20).Set(k, k, k);
        F(float, p, 0x2c) = k;
        char* c2 = F(char*, p, 0xc);
        Vec3f d = F(Vec3f, c2, 0x4ac) - F(Vec3f, c2, 0x4a0);
        V(0x30) = d;
        V(0x30).Normalize();
        V(0x30) = V(0x30) + V(0x30);
        Vec3f* n = &F(Vec3f, F(char*, p, 0), 0x64);
        float z = lbl_8036412C[0];
        n->x = z; n->z = z; n->y = z;
    }
    F(int, p, 0x3c) = fn_80293088(lbl_8035B73C, p + 0x48, 0, 0, 0, 0, 0, 0, -1);
    F(float, p, 0x44) = lbl_80364138[0];
    char* e = F(char*, F(char*, F(char*, p, 0), 0x5bc4), 0x80);
    int kind = e ? ((Ev*)e)->s4() : 0;
    if (kind == 10) {
        char* s = fn_8021467C(lbl_8040572C + 0x70, 10);
        F(float, p, 0x1c) = F(float, s, 0x164);
        fn_800FE834(s, lbl_8036413C[0], 0);
        fn_800FED0C(s, 1);
    }
    fn_80154514(p + 0x58);
    char* c3 = F(char*, p, 0xc);
    F(char*, F(char*, p, 0), 0x28) = c3;
    if (c3) F(unsigned, c3, 0x10c) |= 0x10000;
    return p + 0x58;
}

// ppcdiff-run: PPC_RETF=fn_8016AFE0=0.0,fn_8026BB1C=100.0 PPC_POKE=a1+0x9f0=0x3f800000,a1+0x954=1
// ppcdiff-run: PPC_RETF=fn_8016AFE0=0.0,fn_8026BB1C=100.0 PPC_POKE=a1+0x9f0=0x3f800000,a1+0x954=0,a1+0x95c=1
// ppcdiff-run: PPC_RETF=fn_8016AFE0=0.0,fn_8026BB1C=0.5 PPC_POKE=a1+0x9f0=0x3f800000,a1+0x954=1
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#define VEC_ONE 1.0f
#include "math/vec.h"
extern "C" {
void fn_80171310(Vec3f*, char*, int);   // out a1=3
Vec3f fn_8016AD48(int, float);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
Vec3f fn_8016ABE8(int, float);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
float fn_8016AFE0(Vec3f*, Vec3f*, Vec3f*);   // in a1=3 a2=3 a3=3
void fn_80173DE4(char*, Vec3f*, Vec3f*);   // in a2=3 a3=3
float fn_8026BB1C(int);
void fn_80177E74(char*, float, int);
void fn_801C0E70(char*);
void fn_801187FC(char*, int, int, int, int, int);
float fn_8018CF54(float);
}
#define G F(GP(char), p, 0)

// Slide the player p along its path handle (+0xa5c state, handle at c+4): keep the speed +0xbec outside
// the dead zone, advance the path position +0x9f0, re-orient to the path tangent and move; at the end
// of the path (or when the flag says so) leave the slide state.
extern "C" void fn_80173874(char* p, float dt) {
    int flag = 0;
    if (F(S32, p, 0x954) == 0 && F(S32, p, 0x95c) != 0) flag = 1;
    char* c = p + 0xa5c;
    int h = F(S32, c, 4);
    F(F32, p, 0xbf4) = 0.0f;
    if (!OLt(F(F32, p, 0xbec), 0.0f) && OLt(F(F32, p, 0xbec), 8.0f)) {
        F(F32, p, 0xbec) = 8.0f;
    } else if (!OGt(F(F32, p, 0xbec), 0.0f) && !OLe(F(F32, p, 0xbec), -8.0f)) {
        F(F32, p, 0xbec) = -8.0f;      // also where a NaN speed ends up, as in the original
    }
    Vec3f Q = Vec3f(F(F32, G, 0x40), F(F32, G, 0x44), F(F32, G, 0x48));
    Vec3f R = Q;
    fn_80171310(&Q, p, 0);
    Vec3f t1 = Q;
    Q = fn_8016AD48(h, F(F32, p, 0x9f0));
    Vec3f t2 = Q;
    Q = fn_8016ABE8(h, F(F32, p, 0x9f0));
    Vec3f t3 = Q;
    float k = fn_8016AFE0(&t1, &t2, &t3);
    float z = fabsf(F(F32, p, 0xbec)) * dt * k + F(F32, p, 0x9f0);
    F(F32, p, 0x9f0) = z;
    Vec3f U = Vec3f(0.0f, 1.0f, 0.0f);
    Q = fn_8016AD48(h, z);
    Vec3f V8 = Q;
    if (!((R * V8).Ref().Sum() >= 0.0f)) {
        Q = Vec3f(-V8.x, -V8.y, -V8.z);
        V8 = Q;
    }
    V8 *= 1.0f / fn_8018CF54((V8 * V8).Ref().Sum());
    Q = V8;
    Vec3f U2 = U;
    fn_80173DE4(p, &Q, &U2);
    float r = 0.0f;
    if (F(F32, p, 0x9f0) >= 0.0f) r = fn_8026BB1C(h);
    if (!(F(F32, p, 0x9f0) >= 0.0f && F(F32, p, 0x9f0) <= r && flag == 0)) {
        Vec3f mv = F(Vec3f, G, 0x64) * dt;
        F(Vec3f, G, 0x34) = F(Vec3f, G, 0x34) + mv;
        if (flag == 0) {
            fn_80177E74(c, 0.0f, 0);
            fn_80177E74(c, 0.0f, 1);
            fn_80177E74(c, 0.0f, 2);
        }
        F(S32, p, 0xa5c) = 3;
        F(S32, c, 4) = 0;
        fn_801C0E70(p + 0x988);
        fn_801187FC(G, 0x2009, 0, 0, 0, 1);
    } else {
        char* g2 = G;
        Q = fn_8016ABE8(h, F(F32, p, 0x9f0));
        F(Vec3f, g2, 0x34) = Q;
    }
}

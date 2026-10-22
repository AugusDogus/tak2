#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa7c=0,a1+0x974=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x92600000,0x92600000=0x10,0x92600824=1,a1+0xa3c=0x92700000,0x92700000=0x20
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa7c=0,a1+0x974=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x92600000,0x92600000=0x20,a1+0xa3c=0x92700000,0x92700000=0x10,0x92700824=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId2 { S32 val; S32 mask; };
extern "C" {
extern TypeId2 lbl_803C5E8C[];
extern F32 lbl_803D527C[];     // game time
extern F32 lbl_8035C950[], lbl_8035C954[], lbl_8035C958[], lbl_8035C95C[], lbl_8035C960[];
extern F32 lbl_8035C964[], lbl_8035C968[], lbl_8035C96C[], lbl_8035C970[], lbl_8035C974[], lbl_8035C978[];
extern char lbl_8035C934[];      // "woody_explode"
extern char lbl_8035C944[];      // "wGruntDie"
void fn_800DA1F0(char*, char*);
void fn_801C0BFC(char*, Vec3f*, int);
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
void fn_800B6808(char*, int);
float fn_8018CF54(float);
int fn_8023B8C8(char*, int, int, int, int);
void fn_800D0D1C(char*);
void fn_800D0928(char*);
void fn_800D16B4(char*, float);
void fn_80252418(char*);
void fn_8020B644(char*);
int fn_800D8010(char*, int);
int fn_800DA568(char*, int, int);
void fn_800D2E30(char*, float);
void fn_8023AF58(char*, float);
}
struct Body { char pad[0x30]; VS8(a) VS3(b) virtual void s11(int); };
static inline bool IsS(int id, TypeId2* t) { return (id & t->mask) == t->val; }

// Landing/jump state machine (p+0x934: 0 start, 1 airborne, 5 settle); p+0x960 locks it once done.
extern "C" void fn_800C8AA8(char* p) {
    float one = lbl_8035C950[0];
    if (F(int, p, 0x960) != 0) return;
    switch (F(int, p, 0x934)) {
    case 0: {
        if (F(char*, p, 0xa7c)) fn_800DA1F0(F(char*, p, 0xa7c), p);
        float zero = lbl_8035C954[0];
        F(float, p, 0x948) = zero;
        if (F(unsigned, p, 0x974) & 2) {
            Vec3f* pos = &F(Vec3f, p, 0x34);
            float dur = lbl_8035C958[0];
            fn_801C0BFC(lbl_8035C934, pos, 0);
            Vec3f v = *pos;
            v.y = v.y + lbl_8035C950[0];
            fn_8028D774(lbl_8035C944, &v, 0, 0, 0, 0, zero, lbl_8035C950[0], lbl_8035C950[0], lbl_8035C950[0], 0, -1, 0, 0);
            F(float, p, 0x948) = dur;
            fn_800B6808(p, 1);
        } else {
            F(float, p, 0x948) = one;
            F(float, p, 0x890) = lbl_803D527C[0] + lbl_8035C95C[0];
            Vec3f v = F(Vec3f, p, 0x34) - F(Vec3f, p, 0xa54);
            v *= one / fn_8018CF54((v * v).Ref().Sum());
            F(float, p, 0x534) = lbl_8035C964[0];
            v *= lbl_8035C960[0];
            v.y = lbl_8035C968[0];
            F(Vec3f, p, 0x64) = v;
            F(float, p, 0x38) = F(float, p, 0x38) + lbl_8035C96C[0];
            char* t = F(char*, p, 0xa38);
            if (t != 0 && IsS(*(S32*)t, lbl_803C5E8C) && F(int, t, 0x824) == 1) {
                v = Vec3f(zero, zero, zero);
                F(Vec3f, p, 0x64) = v;
                fn_800B6808(p, 1);
                break;
            }
            fn_8023B8C8(p, 0x700, 1, 0, 0);
            fn_800B6808(p, 1);
            F(int, p, 0x960) = 1;
            F(float, p, 0x964) = lbl_803D527C[0];
        }
        break;
    }
    case 1: {
        fn_800D0D1C(p);
        F(float, p, 0x534) = lbl_8035C970[0];
        ((Body*)p)->s11(1);
        float t = F(float, p, 0x948);
        fn_800D0928(p);
        fn_800D16B4(p, t);
        fn_80252418(p);
        fn_8020B644(p);
        Vec3f v(lbl_8035C954[0], lbl_8035C954[0], lbl_8035C954[0]);
        F(Vec3f, p, 0x64) = v;
        if (F(float, p, 0x58c) > lbl_8035C974[0]) F(Vec3f, p, 0x34) = F(Vec3f, p, 0xa84);
        fn_800B6808(p, 5);
        break;
    }
    case 5:
        if (F(float, p, 0x890) < lbl_803D527C[0]) {
            if (F(char*, p, 0xa7c)) {
                int a = fn_800D8010(F(char*, p, 0xa7c), 2);
                int g = fn_800DA568(F(char*, p, 0xa7c), 5, 2);
                if (g > 0 ? a != 1 : a != 0) break;
            }
            if (F(float, p, 0x948) > lbl_8035C95C[0]) fn_800D2E30(p, lbl_8035C978[0]);
            else fn_800D2E30(p, lbl_8035C950[0]);
            fn_8023AF58(p, lbl_8035C954[0]);
        }
        break;
    default:
        break;
    }
}

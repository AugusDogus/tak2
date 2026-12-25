#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa7c=0,a1+0x974=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x92600000,0x92600000=0x10,0x92600824=1,a1+0xa3c=0x92700000,0x92700000=0x20
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa7c=0,a1+0x974=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x92600000,0x92600000=0x20,a1+0xa3c=0x92700000,0x92700000=0x10,0x92700824=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5E8C[];
extern F32 lbl_803D527C[];               // game time
int fn_800DA1F0(char*, char*);
int fn_801C0BFC(const char*, Vec3f*, int);
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // in a2=3
void fn_800B6808(char*, int);            // set action
int fn_8023B8C8(char*, int, int, int, int);   // play animation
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
static inline int IsType(char* o, TypeId* t) { return (F(U32, o, 0) & t->mask) == t->value; }
static inline Vec3f Sub(const Vec3f& a, const Vec3f& b)
{
    float y = b.y, z = b.z;
    return Vec3f(a.x - b.x, a.y - y, a.z - z);
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void AddY(Vec3f& v, float d) { v.y += d; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }

// Landing/jump state machine (p+0x934: 0 start, 1 airborne, 5 settle); p+0x960 locks it once done.
extern "C" void fn_800C8AA8(char* p)
{
    float scale = 1.0f;
    if (F(S32, p, 0x960) != 0) return;
    switch (F(S32, p, 0x934)) {
    case 0:
        if (F(GP(char), p, 0xa7c)) fn_800DA1F0(F(GP(char), p, 0xa7c), p);
        F(F32, p, 0x948) = 0.0f;
        if (F(U32, p, 0x974) & 2) {
            scale = 2.25f;
            fn_801C0BFC("woody_explode", (Vec3f*)(p + 0x34), 0);
            PORT_TEMP0(Vec3f, pos);
            pos = *(Vec3f*)(p + 0x34);
            AddY(pos, 1.0f);
            fn_8028D774("wGruntDie", &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            F(F32, p, 0x948) = scale;
            fn_800B6808(p, 1);
        } else {
            F(F32, p, 0x948) = scale;
            F(F32, p, 0x890) = lbl_803D527C[0] + 2.0f;
            Vec3f v;
            v = Sub(*(Vec3f*)(p + 0x34), *(Vec3f*)(p + 0xa54));
            NormFast(v);
            v = v * 2.5f;
            SetY(v, 8.0f);
            F(F32, p, 0x534) = -15.0f;
            F(Vec3f, p, 0x64) = v;
            AddY(*(Vec3f*)(p + 0x34), 0.75f);
            char* t = F(GP(char), p, 0xa38);
            if (t != 0 && IsType(t, lbl_803C5E8C) && F(S32, t, 0x824) == 1) {
                Zero(v);
                F(Vec3f, p, 0x64) = v;
                fn_800B6808(p, 1);
            } else {
                fn_8023B8C8(p, 0x700, 1, 0, 0);
                fn_800B6808(p, 1);
                F(S32, p, 0x960) = 1;
                F(F32, p, 0x964) = lbl_803D527C[0];
            }
        }
        break;
    case 1: {
        fn_800D0D1C(p);
        F(F32, p, 0x534) = -9.81f;
        ((Body*)p)->s11(1);
        float t = F(F32, p, 0x948);
        fn_800D0928(p);
        fn_800D16B4(p, t);
        fn_80252418(p);
        fn_8020B644(p);
        Vec3f v;
        Zero(v);
        F(Vec3f, p, 0x64) = v;
        if (!(F(F32, p, 0x58c) <= 0.1f)) F(Vec3f, p, 0x34) = F(Vec3f, p, 0xa84);
        fn_800B6808(p, 5);
        break;
    }
    case 5:
        if (!(F(F32, p, 0x890) >= lbl_803D527C[0])) {
            if (F(GP(char), p, 0xa7c)) {
                int a = fn_800D8010(F(GP(char), p, 0xa7c), 2);
                if (fn_800DA568(F(GP(char), p, 0xa7c), 5, 2) > 0 ? a != 1 : a != 0) break;
            }
            if (!(F(F32, p, 0x948) <= 2.0f)) fn_800D2E30(p, 3.5f);
            else fn_800D2E30(p, 1.0f);
            fn_8023AF58(p, 0.0f);
        }
        break;
    }
}

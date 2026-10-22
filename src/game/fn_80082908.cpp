#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Msg { S32 type; S32 kind; Vec3f pos; F32 r1, r2, r3; S32 fire; S32 pad; Msg() { type = 0; kind = -1; } };
extern "C" {
extern char lbl_80354144[];
extern char lbl_803D5340[];
extern GP(char) lbl_8040572C;
int fn_8028D774(char*, Vec3f*, char*, int, int, int, float, float, float, float, int, int, int, int);
void fn_801CA8D4(char*, int, Msg*, int);
void fn_80215348(float, float, float, float, float, char*, Vec3f*);
void fn_801C0BFC(const char*, Vec3f*, int);
}
// Fire acorn fuse: count down, then explode (hit effect, fire blast message 0xb0015, camera shake
// and a sound by size); 1 while still burning (owns its literals).
extern "C" int fn_80082908(char* o, float dt)
{
    if (!(F(float, o, 0xac) <= 0.0f)) {
        float t = F(float, o, 0xac) - dt;
        F(float, o, 0xac) = t;
        if (!(t > 0.0f)) {
            Vec3f* p = &F(Vec3f, o, 0xc);
            fn_8028D774(lbl_80354144, p, o + 0x30, 0, 0, 0, 0.0f, F(float, o, 0xa4), 1.0f, 1.0f, 0, -1, 0, 0);
            Msg m;
            m.type = 3;
            m.pos = *p;
            float s = F(float, o, 0xa4);
            m.r1 = s;
            m.r2 = s + s;
            m.r3 = 0.2f;
            m.fire = 1;
            fn_801CA8D4(lbl_803D5340, 0xb0015, &m, 0);
            Vec3f q = *p;
            float sz = F(float, o, 0xa4);
            fn_80215348(sz, sz * 0.25f, 20.0f, 5.0f, 15.0f, lbl_8040572C, &q);
            if (!(F(float, o, 0xa4) <= 0.9f)) fn_801C0BFC("large_explode", p, 0);
            else fn_801C0BFC("napalm_ignite", p, 0);
            return 0;
        }
    }
    return 1;
}
// ppcdiff-run: PPC_POKE=a1+0xac=0 PPC_ARGS=f1=0.1
// ppcdiff-run: PPC_POKE=a1+0xac=0x3f800000,a1+0xa4=0x3f800000 PPC_ARGS=f1=0.1
// ppcdiff-run: PPC_POKE=a1+0xac=0x3dcccccd,a1+0xa4=0x3f800000,0x8040572C=0x92700000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0xac=0x3dcccccd,a1+0xa4=0x3f000000,0x8040572C=0x92700000 PPC_ARGS=f1=0.5

#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=0x1a,a1+0x8dc=0,a1+0x8e0=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x92c=0x1a,a1+0x8dc=7,a1+0x8e0=0
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern F32 lbl_8035C7A0[]; }
#define VEC_ONE lbl_8035C7A0[0]
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8035C794[], lbl_8035C798[], lbl_8035C79C[], lbl_8035C7A4[], lbl_8035C7A8[], lbl_8035C7AC[], lbl_8035C7B0[];
extern F32 lbl_803D527C[];
extern char lbl_8035C738[], lbl_8035C744[], lbl_8035C754[], lbl_8035C768[], lbl_8035C778[], lbl_8035C788[], lbl_8034B96C[];
void fn_801C0E70(char*);
int fn_801C0C2C(char*, char*, float, float, int);
int fn_801C0BD0(char*, char*, char*, float, float);
void fn_801C0BFC(char*, Vec3f*, int);
int fn_8023B8C8(char*, int, int, int, int);
int fn_8023B99C(char*, const char*);
Vec3f fn_8023BE98(char*, int);
Vec3f fn_8023BE1C(char*, int, const Vec3f&);
void fn_8023AF58(char*, float);
char* fn_80293088(const char*, Vec3f*, int, Vec3f*, int, int, int, int, int);
int fn_80294BF0(char*);
void fn_800B6808(char*, int);
void fn_800B65C8(char*, int);
void fn_801E2328(char*, char*);
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
}
struct Mover { char pad[0x30]; VS1(a) VS2(b) VS8(c) virtual void Hit(int); };  // vptr at +0x30, entry 11

// Projectile state machine (p+0x934: 0 launch, 1 fly, 3 wait, 5 burst), with a trail effect at p+0x8dc.
extern "C" void fn_800C64C8(char* p) {
    if (F(int, p, 0x960) != 0) return;
    switch (F(int, p, 0x934)) {
    case 0: {
        fn_801C0E70(p + 0x8e8);
        Vec3f v = Vec3f(0.0f, 4.0f, -2.0f);
        v = v * F(Mtx33, p, 0x40);
        fn_8023B8C8(p, 0x300, 1, 0, 0);
        fn_801C0C2C(lbl_8035C738, p + 0x34, 1.0f, 0.0f, 0);
        fn_801C0C2C(lbl_8035C744, p + 0x34, 1.0f, 0.0f, 0);
        fn_801C0BD0(lbl_8035C754, p, p + 0x8e8, 1.0f, 0.0f);
        F(float, p, 0x968) = lbl_803D527C[0] + 2.0f;
        if (F(int, p, 0x92c) == 0x1a) {
            if (F(int, p, 0x8dc) != 0) {
                fn_80294BF0(F(char*, p, 0x8dc));
                F(int, p, 0x8dc) = 0;
            }
            Vec3f np = fn_8023BE98(p, fn_8023B99C(p, lbl_8034B96C));
            F(Vec3f, p, 0x954) = np;
            Vec3f w = Vec3f(0.0f, 0.0f, 0.0f);
            F(float, p, 0x968) = F(float, p, 0x968) + 2.0f;
            w.y = 2.0f;
            w.z = 1.0f;
            F(char*, p, 0x8dc) = fn_80293088(lbl_8035C768, &F(Vec3f, p, 0x954), 0, &w, 0, 0, 0, 0, -1);
            Vec3f d = F(Vec3f, p, 0x34) - F(Vec3f, p, 0x90c);
            v = d;
            v.y = v.y + 1.0f;
            v.Normalize();
            v = v * 6.0f;
            F(float, p, 0x534) = -1.5f;
            F(int, p, 0x4b0) = 0;
        }
        F(Vec3f, p, 0x64) = v;
        fn_800B6808(p, 1);
        break;
    }
    case 1: {
        if (F(int, p, 0x8dc) != 0) {
            Vec3f w = Vec3f(0.0f, 0.0f, 0.0f);
            w.z = 0.1f;
            Vec3f r = w * F(Mtx33, p, 0x40);
            w = r;
            Vec3f np = fn_8023BE1C(p, fn_8023B99C(p, lbl_8034B96C), w);
            F(Vec3f, p, 0x954) = np;
        }
        if (!(lbl_803D527C[0] <= F(float, p, 0x968))) {
            F(int, p, 0x94c) = 0;
            fn_800B6808(p, 5);
        }
        break;
    }
    case 3:
        if (!(lbl_803D527C[0] <= F(float, p, 0x968))) fn_800B65C8(p, 1);
        break;
    case 5: {
        if (F(int, p, 0x8dc) != 0) {
            fn_80294BF0(F(char*, p, 0x8dc));
            F(int, p, 0x8dc) = 0;
        }
        fn_801C0E70(p + 0x8e8);
        Vec3f pos = F(Vec3f, p, 0x34);
        if (F(int, p, 0x410) != 0) {
            F(int, p, 0x868) = 1;
            fn_801E2328(p, p + 0xa84);
            ((Mover*)(p))->Hit(1);
            F(float, p, 0x968) = lbl_803D527C[0] + F(float, p, 0x890);
            fn_800B6808(p, 3);
        } else {
            fn_8023AF58(p, 0.0f);
        }
        fn_801C0BFC(lbl_8035C778, &F(Vec3f, p, 0x34), 0);
        fn_8028D774(lbl_8035C788, &pos, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
        break;
    }
    default:
        break;
    }
}

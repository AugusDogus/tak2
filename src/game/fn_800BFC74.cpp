#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern F32 lbl_8035C480[]; }
#define VEC_ONE lbl_8035C480[0]
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8035C484[], lbl_8035C488[], lbl_8035C48C[];
int fn_8023B8C8(char*, int, int, int, int);
void fn_800B5820(char*, const Vec3f&);
void fn_800B6808(char*, int);
void fn_800B65C8(char*, int);
void fn_801E8AE8(char*, float);
unsigned fn_802AFFB4(char*);
}

// Thrown-object state machine (p+0x934: 0 launch toward p+0x90c, 1 fly, 5 settle); p+0x960 locks it.
extern "C" void fn_800BFC74(char* p) {
    Vec3f v0;
    Vec3f v1;
    if (F(int, p, 0x960) != 0) return;
    switch (F(int, p, 0x934)) {
    case 0: {
        fn_8023B8C8(p, 0x500, 1, 0, 0);
        char* t = p + 0x90c;
        v0 = F(Vec3f, p, 0x34) - *(Vec3f*)t;
        v0.Normalize();
        v0 *= lbl_8035C484[0];
        v0 = v0 + *(Vec3f*)t;
        fn_800B5820(p, v0);
        F(int, p, 0xa20) = 0;
        F(float, p, 0xa2c) = lbl_8035C488[0];
        fn_800B6808(p, 1);
        break;
    }
    case 1:
        if (F(int, p, 0xa20) != 0) {
            v1 = F(Vec3f, p, 0x34) - F(Vec3f, p, 0x90c);
            v1.Normalize();
            v1 *= lbl_8035C48C[0];
            F(Vec3f, p, 0x64) = v1;
            F(int, p, 0x4f0) = 0;
        } else {
            F(int, p, 0x4f0) = 1;
            Vec3f z = Vec3f(lbl_8035C488[0], lbl_8035C488[0], lbl_8035C488[0]);
            F(Vec3f, p, 0x64) = z;
            if (fn_802AFFB4(F(char*, p, 0x80) + 0x108) > 0x19) fn_800B6808(p, 5);
        }
        break;
    case 5:
        if (F(float, p, 0x918) > F(float, p, 0x840)) {
            fn_801E8AE8(p, lbl_8035C488[0]);
            fn_8023B8C8(p, 0x600, 0, 0, 0);
            fn_800B65C8(p, 1);
        } else if (F(float, p, 0x918) < F(float, p, 0x850)) {
            fn_801E8AE8(p, lbl_8035C488[0]);
            fn_8023B8C8(p, 0x600, 0, 0, 0);
            fn_800B65C8(p, 3);
        } else {
            fn_800B6808(p, 0);
        }
        break;
    default:
        break;
    }
}

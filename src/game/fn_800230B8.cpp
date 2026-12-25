#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
float fn_802AB6B8(void*, void*);
void fn_8002E950(void*, int, float, float);   // particle controller init
int fn_803092F0(Vec3f* pos, Vec3f* vel, int, int, float, float, float, float, float, float, float,
                int, float, void* ctl, Vec4f* c0, Vec4f* c1,
                Vec4f* c2, float, float, int, float, float);
}
struct Ctl {
    S32 kind;
    F32 a, b;
    S32 blk;
    S32 pad;
    Ctl(int k, float x, float y) { blk = 0; fn_8002E950(this, k, x, y); }
};

// Script (x, y, z, vx, vy, vz): particle burst at (x, y, z), except in level 13.
extern "C" void fn_800230B8(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    float vx = fn_802AB6B8(a, b);
    float vy = fn_802AB6B8(a, b);
    float vz = fn_802AB6B8(a, b);
    Vec3f pos(x, y, z);
    Vec3f vel(vx, vy, vz);
    int ok = 1;
    if (F(int, F(char*, lbl_80404F64, 0x3a0), 0x4) == 0xd) ok = 0;
    if (ok) {
        Vec4f c0(1.0f, 1.0f, 1.0f, 1.0f);
        Vec4f c1(1.0f, 1.0f, 1.0f, 1.0f);
        Vec4f c2(1.0f, 1.0f, 1.0f, 0.0f);
        fn_803092F0(&pos, &vel, 0xa, 0xf, 1.8f, 1.0f, 1.6f, 0.1f, 0.0f, 2.0f, 10.0f,
                    0, 0.05f, new Ctl(1, -10.0f, 0.1f), &c0, &c1,
                    &c2, 0.125f, 0.0f, 0, 0.0f, 0.0f);
    }
}
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=0xd
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=5 PPC_SEEDSTUB=1

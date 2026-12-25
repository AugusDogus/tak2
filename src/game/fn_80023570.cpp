#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);

void fn_8002E950(void*, int, float, float);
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

// Script (x, y, z, vx, vy, vz): particle burst (fire) at (x, y, z).
extern "C" void fn_80023570(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    float vx = fn_802AB6B8(a, b);
    float vy = fn_802AB6B8(a, b);
    float vz = fn_802AB6B8(a, b);
    Vec4f c0(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f c1(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f c2(1.0f, 1.0f, 1.0f, 0.0f);
    Vec3f pos(x, y, z);
    Vec3f vel(vx, vy, vz);
    Vec3f* pp = &pos;
    Vec3f* pv = &vel;
    Ctl* ctl = new Ctl(1, -10.0f, 0.2f);
    fn_803092F0(pp, pv, 0xa, 0xf, 1.8f, 1.6f, 2.6f, 0.0f, 0.0f, 4.0f, 8.0f,
                0, 0.0f, ctl, &c0, &c1,
                &c2, 0.0f, 0.0f, 0, 0.0f, 0.0f);
}

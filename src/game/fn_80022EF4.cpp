#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void*, void*);
void* fn_801BB8D8(int);                 // new
void fn_8002E950(void*, int, float, float);
void fn_803092F0(Vec3f* pos, Vec3f* vel, int, int, int, void* ctl, Vec4f* c0, Vec4f* c1,
                 float, float, float, float, float, float, float, float,
                 Vec4f* c2, float, float, int, float, float);
}

// Script (x, y, z, vx, vy, vz): spawn a particle burst (fn_803092F0) at (x, y, z) with a new
// 0x14-byte controller (fn_8002E950).
extern "C" void fn_80022EF4(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    float vx = fn_802AB6B8(a, b);
    float vy = fn_802AB6B8(a, b);
    float vz = fn_802AB6B8(a, b);
    Vec3f pos(x, y, z);
    Vec3f vel(vx, vy, vz);
    Vec4f c0(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f c1(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f c2(1.0f, 1.0f, 1.0f, 0.0f);
    char* ctl = (char*)fn_801BB8D8(0x14);
    F(int, ctl, 0xc) = 0;
    fn_8002E950(ctl, 1, -10.0f, 0.05f);
    fn_803092F0(&pos, &vel, 0xa, 0xf, 0, ctl, &c0, &c1,
                1.8f, 1.0f, 1.6f, 0.4f, 3.0f, 2.0f, 10.0f, 0.025f,
                &c2, 0.125f, 0.0f, 0, 0.0f, 0.0f);
}

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void* fn_801BB8D8(int);                 // new
void fn_8002E950(void*, int, float, float);
int fn_803092F0(Vec3f* pos, Vec3f* vel, int, int, int, void* ctl, Vec4f* c0, Vec4f* c1,
                float, float, float, float, float, float, float, float,
                Vec4f* c2, float, float, int, float, float);

void fn_803096D0(int, Vec3f*, Vec3f*);
}

// Script (system, x, y, z, vx, vy, vz): fn_803096D0(system, pos, vel).
extern "C" void fn_80023490(char* a, void* b) {
    int s = fn_802AB650(a, b);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    float vx = fn_802AB6B8(a, b);
    float vy = fn_802AB6B8(a, b);
    float vz = fn_802AB6B8(a, b);
    Vec3f p(x, y, z);
    Vec3f v(vx, vy, vz);
    fn_803096D0(s, &p, &v);
}

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);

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
extern "C" void RiftBreakEffect(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    float vx = ts_PopFloat(a, b);
    float vy = ts_PopFloat(a, b);
    float vz = ts_PopFloat(a, b);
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

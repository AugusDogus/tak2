#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void*, void*);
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

// Script (x, y, z, vx, vy, vz): spawn a particle burst (fn_803092F0) at (x, y, z) with a new
// 0x14-byte controller (fn_8002E950).
extern "C" void Rift__SpawnEffect(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    float vx = ts_PopFloat(a, b);
    float vy = ts_PopFloat(a, b);
    float vz = ts_PopFloat(a, b);
    Vec3f pos(x, y, z);
    Vec3f vel(vx, vy, vz);
    Vec4f c0(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f c1(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f c2(1.0f, 1.0f, 1.0f, 0.0f);
    fn_803092F0(&pos, &vel, 0xa, 0xf, 1.8f, 1.0f, 1.6f, 0.4f, 3.0f, 2.0f, 10.0f,
                0, 0.025f, new Ctl(1, -10.0f, 0.05f), &c0, &c1,
                &c2, 0.125f, 0.0f, 0, 0.0f, 0.0f);
}

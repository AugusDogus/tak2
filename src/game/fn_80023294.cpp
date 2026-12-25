#include "port/types.h"
#include "math/vec.h"
struct Obj {
    char pad0[0x34];
    Vec3f pos;                          // +0x34
    char pad40[0x13c - 0x40];
    Vec3f p0;                           // +0x13c
    Vec3f p1;                           // +0x148
};
extern "C" {
void ts_PushInt(void*, void*, int);
void fn_8002E950(void*, int, float, float);
int fn_803092F0(Vec3f* pos, Vec3f* vel, int, int, float, float, float, float, float, float, float,
                int, float, void* ctl, Vec4f* c0, Vec4f* c1,
                Vec4f* c2, float, float, int, float, float);
Obj* fn_8020C470(void*);
void* ParticleEmitter_Create(const char* name, Vec3f* pos, void*, int, int, int, int, int, int);  // spawn
}

struct Ctl {
    S32 kind;
    F32 a, b;
    S32 blk;
    S32 pad;
    Ctl(int k, float x, float y) { blk = 0; fn_8002E950(this, k, x, y); }
};

// Script (object): spray particles along the object's segment (+0x13c -> +0x148) and spawn
// "VortexSwirl" at the object; push the particle system.
extern "C" void DreamCollapse__Create(char* a, void* b) {
    Vec3f pos(0.0f, 0.0f, 0.0f);
    Vec3f vel(0.0f, 0.0f, 1.0f);
    Obj* o = fn_8020C470(a);
    Vec3f& s0 = o->p0;
    Vec3f& s1 = o->p1;
    float dx = s1.x - s0.x;
    float slope = (s1.y - s0.y) / dx;
    float dz = s1.z - s0.z;
    float h = dx * 0.5f;
    Vec4f c0(0.0f, 0.0f, 0.0f, 1.0f);
    Vec4f c1(0.95f, 0.95f, 0.95f, 1.0f);
    Vec4f c2(1.0f, 1.0f, 1.0f, 0.0f);
    Ctl* ctl = new Ctl(1, -10.0f, 0.1f);
    int ps = fn_803092F0(&pos, &vel, 0x14, 0x1e, slope, h * 0.99f, h, 0.0f, 0.0f, 0.0f, 5.0f,
                         0, 0.1f, ctl, &c0, &c1,
                         &c2, 1.0f, 0.0f, 1, 0.75f, dz);
    ParticleEmitter_Create("VortexSwirl", &o->pos, 0, 0, 0, 0, 0, 0, -1);
    ts_PushInt(a, b, ps);
}

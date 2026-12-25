#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Msg { S32 type; S32 kind; Vec3f pos; F32 r1, r2, r3; S32 fire; S32 pad; Msg() { type = 0; kind = -1; } };
extern "C" {
extern char lbl_80354144[];
extern char gEvents[];
extern GP(char) gCameraMgr;
int ParticleEffect_Spawn(char*, Vec3f*, char*, int, int, float, float, int, float, float, int, int, int, int);
void fn_801CA8D4(char*, int, Msg*, int);
void fn_80215348(float, float, float, float, float, char*, Vec3f*);
int Sfx_Play3DAtPos(const char*, Vec3f*, int);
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
            ParticleEffect_Spawn(lbl_80354144, p, o + 0x30, 0, 0, 0.0f, F(float, o, 0xa4), 0, 1.0f, 1.0f, 0, -1, 0, 0);
            Msg m;
            m.type = 3;
            m.pos = *p;
            float s = F(float, o, 0xa4);
            m.r1 = s;
            m.r2 = s + s;
            m.r3 = 0.2f;
            m.fire = 1;
            fn_801CA8D4(gEvents, 0xb0015, &m, 0);
            Vec3f q = *p;
            float sz = F(float, o, 0xa4);
            fn_80215348(sz, sz * 0.25f, 20.0f, 5.0f, 15.0f, gCameraMgr, &q);
            if (!(F(float, o, 0xa4) <= 0.9f)) Sfx_Play3DAtPos("large_explode", p, 0);
            else Sfx_Play3DAtPos("napalm_ignite", p, 0);
            return 0;
        }
    }
    return 1;
}

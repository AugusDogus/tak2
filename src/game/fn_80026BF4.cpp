#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gCameraMgr;              // camera
extern char gEvents[];             // message dispatcher
extern char lbl_80347238[];             // "tenticle8a"
extern char lbl_80347244[];             // "AxeSwing"
char* ts_PopInt(void*, void*);
char* fn_8023B9F8(void*, const char*);
Vec3f CActor_GetBonePos(void*, int);          // node world position
void fn_80215348(float, float, float, float, float, void*, Vec3f);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
void CEventDispatcher_SendTo(void*, int, void*, void*, void*);
}
struct BlastMsg {
    S32 a, b;
    Vec3f pos;
    F32 half, radius, power;
    S32 on;
};

// Script (target, tentacle): axe swing at the tentacle tip ("tenticle8a" + 0.5 up): camera
// shake, effect, and a blast (0xb0015) on the target if it is within 3.5 horizontally and not
// more than 0.5 above the tip.
extern "C" void Nightmare__SrlacTenticleGroundPound(char* a, void* b) {
    char* o = (char*)ts_PopInt(a, b);
    char* t = (char*)ts_PopInt(a, b);
    Vec3f p;
    Vec3f d;
    p = CActor_GetBonePos(t, F(unsigned char, fn_8023B9F8(t, lbl_80347238), 0xde));
    Vec3f* op = &F(Vec3f, o, 0x34);
    d = *op - p;
    float up = 0.5f;
    Vec3f* pp = &p;
    pp->y = F(float, t, 0x38) + up;
    fn_80215348(0.75f, 0.2f, 20.0f, 3.0f, 15.0f, gCameraMgr, p);
    ParticleEffect_Spawn(lbl_80347244, pp, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (sqrtf(d.x * d.x + d.z * d.z) < 3.5f && op->y - pp->y < up) {
        BlastMsg m;
        BlastMsg* pm = &m;
        m.a = 0;
        pm->b = -1;
        m.pos = p;
        m.radius = 3.5f;
        m.half = 2.5f;
        m.power = 0.25f;
        m.on = 1;
        CEventDispatcher_SendTo(gEvents, 0xb0015, pm, t, o);
    }
}

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;              // camera
extern char lbl_803D5340[];             // message dispatcher
extern char lbl_80347238[];             // "tenticle8a"
extern char lbl_80347244[];             // "AxeSwing"
char* fn_802AB650(void*, void*);
char* fn_8023B9F8(void*, const char*);
Vec3f fn_8023BE98(void*, int);          // node world position
void fn_80215348(float, float, float, float, float, void*, Vec3f);
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
void fn_801CA81C(void*, int, void*, void*, void*);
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
extern "C" void fn_80026BF4(char* a, void* b) {
    char* o = (char*)fn_802AB650(a, b);
    char* t = (char*)fn_802AB650(a, b);
    Vec3f p;
    Vec3f d;
    p = fn_8023BE98(t, F(unsigned char, fn_8023B9F8(t, lbl_80347238), 0xde));
    Vec3f* op = &F(Vec3f, o, 0x34);
    d = *op - p;
    float up = 0.5f;
    Vec3f* pp = &p;
    pp->y = F(float, t, 0x38) + up;
    fn_80215348(0.75f, 0.2f, 20.0f, 3.0f, 15.0f, lbl_8040572C, p);
    fn_8028D774(lbl_80347244, pp, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    if (fn_8018CF54(d.x * d.x + d.z * d.z) < 3.5f && op->y - pp->y < up) {
        BlastMsg m;
        BlastMsg* pm = &m;
        m.a = 0;
        pm->b = -1;
        m.pos = p;
        m.radius = 3.5f;
        m.half = 2.5f;
        m.power = 0.25f;
        m.on = 1;
        fn_801CA81C(lbl_803D5340, 0xb0015, pm, t, o);
    }
}

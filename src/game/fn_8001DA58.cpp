#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern char lbl_803D5340[];
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_802AB73C(void*, void*, S32*);
void fn_801BB9E0(void*);
void fn_801BBA44(void*);

extern GP(char) lbl_8040572C;
int fn_8028D774(char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
void fn_801CA8D4(void*, int, void*, void*);
void fn_80215348(float, float, float, float, float, void*, Vec3f*);
}
struct BlastMsg {
    S32 a, b;
    Vec3f pos;
    F32 half, radius, power;
    S32 on;
};

// Script (effect, x, y, z, half, radius, power): spawn effect at (x, y, z), post a blast
// (message 0xb0015) there and shake the camera.
extern "C" void fn_8001DA58(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    int own;
    char* name = fn_802AB73C(a, b, &own);
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = fn_802AB6B8(a, b);
    pp->y = fn_802AB6B8(a, b);
    pp->z = fn_802AB6B8(a, b);
    float h = fn_802AB6B8(a, b);
    float r = fn_802AB6B8(a, b);
    float w = fn_802AB6B8(a, b);
    fn_8028D774(name, pp, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    BlastMsg m;
    BlastMsg* pm = &m;
    m.a = 0;
    pm->b = -1;
    m.pos = p;
    m.on = 1;
    m.half = h;
    m.radius = r;
    m.power = w;
    fn_801CA8D4(lbl_803D5340, 0xb0015, pm, self);
    Vec3f q = p;
    fn_80215348(0.6f, 0.25f, 20.0f, 3.0f, 15.0f, lbl_8040572C, &q);
    if (own) delete name;
}

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);

extern GP(char) gCameraMgr;
extern char gEvents[];
extern const float lbl_80347514[], lbl_80347518[], lbl_8034751C[], lbl_80347520[], lbl_80347524[], lbl_80347528[], lbl_8034752C[];
void fn_801CA8D4(void*, int, void*, void*);
void fn_80215348(float, float, float, float, float, void*, Vec3f*);
}
struct BlastMsg {
    S32 a, b;
    Vec3f pos;
    F32 half, radius, power;
    S32 on;
    BlastMsg() { a = 0; b = -1; }
};

// Script (object): blast of kind (2, 0x67) at the object, with camera shake.
extern "C" void Tlaloc__GroundPound(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    BlastMsg m;
    m.a = 2;
    m.b = 0x67;
    m.pos = F(Vec3f, o, 0x34);
    m.half = lbl_80347514[0];
    float rad = lbl_80347518[0];
    m.radius = rad;
    m.power = lbl_8034751C[0];
    fn_801CA8D4(gEvents, 0xb0015, &m, o);
    Vec3f pos = F(Vec3f, o, 0x34);
    fn_80215348(lbl_80347520[0], lbl_80347524[0], rad, lbl_80347528[0], lbl_8034752C[0], gCameraMgr, &pos);
}

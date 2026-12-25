#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
extern S32 lbl_80405B50;            // static init guard
extern Vec3f lbl_803BEC18[];        // static probe half-extent
extern GP(void) gWater;
extern GP(void) gSplashes;
char* ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
struct Segment;
struct WorldHit { char pad[0x18]; GP(char) surface; };
int fn_802DD678(void*, Segment*, WorldHit*, int);
int fn_802FC184(void*, Segment*, Vec3f*, Vec3f*);
char* fn_802FC418(void*, int);
int strcasecmp(const char*, const char*);   // strcmp
}
struct Segment { Vec3f a, b; Segment(const Vec3f& x, const Vec3f& y) : a(x), b(y) {} };

// Script: 0 if object arg0 stands on the named material (only on level type 0x11), else 1.
extern "C" void DeathGator__IsWaterValid(char* a, void* b) {
    char* o = ts_PopInt(a, b);
    int r = 1;
    if (F(int, F(char*, gWorld, 0x3a0), 0x4) == 0x11) {
        if (!lbl_80405B50) {
            lbl_803BEC18[0].Set(0.0f, 5.0f, 0.0f);
            lbl_80405B50 = 1;
        }
        Segment s(F(Vec3f, o, 0x34) - lbl_803BEC18[0], F(Vec3f, o, 0x34) + lbl_803BEC18[0]);
        char* mat = 0;
        WorldHit wh;
        Vec3f hit;
        if (fn_802DD678(gWater, &s, &wh, 0)) {
            mat = F(char*, wh.surface, 0xcc) + 0x20;
        } else {
            int id = fn_802FC184(gSplashes, &s, &hit, &hit);
            if (id != -1) mat = F(char*, fn_802FC418(gSplashes, id), 0x2cc);
        }
        if (mat && F(int, F(char*, gWorld, 0x3a0), 0x4) == 0x11 && !strcasecmp(mat, "clear_water")) r = 0;
    }
    ts_PushInt(a, b, r);
}

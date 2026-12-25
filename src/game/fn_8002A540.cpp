#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopString(void*, void*, S32*);
int fn_80214620(void*, int);             // camera mode switch
char* CameraList_Find(void*, int);           // camera mode object
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset
int GetPathMgr(void);

extern char lbl_80347364[];   // "shot_curve"
extern F32 lbl_80347370[];
char* PathManager__FindPath(int, const char*, int);
}
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
struct Curve {
    char pad[0x14];
    virtual void v0();
    virtual Vec3f Point(float t);        // +0x10
    virtual void v2();
    virtual float At(const Vec3f& p);    // +0x20
};
extern "C" void fn_8026BB30(Curve*, int);

// Script (time): push where the player lands on "shot_curve" after time at five times the
// player's horizontal speed.
extern "C" void DreamTower__FireWeaponLead(char* a, void* b) {
    float t = ts_PopFloat(a, b);
    Curve* c = (Curve*)PathManager__FindPath(GetPathMgr(), lbl_80347364, -1);
    char* p = Player0();
    Vec3f v = F(Vec3f, p, 0x64);
    Vec3f* pv = &v;
    float d = sqrtf(v.x * v.x + pv->z * pv->z) * lbl_80347370[0] / t;
    fn_8026BB30(c, 1);
    float u;
    {
        Vec3f q = F(Vec3f, p, 0x34);
        u = c->At(q);
    }
    Vec3f pos = c->Point(u + d);
    ts_PushFloat(a, b, pos.x);
    ts_PushFloat(a, b, pos.y);
    ts_PushFloat(a, b, pos.z);
}

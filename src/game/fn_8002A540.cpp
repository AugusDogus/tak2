#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_802AB73C(void*, void*, S32*);
int fn_80214620(void*, int);             // camera mode switch
char* fn_8021467C(void*, int);           // camera mode object
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset
int fn_8026C034(void);

extern char lbl_80347364[];   // "shot_curve"
extern F32 lbl_80347370[];
char* fn_8026C3A4(int, const char*, int);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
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
extern "C" void fn_8002A540(char* a, void* b) {
    float t = fn_802AB6B8(a, b);
    Curve* c = (Curve*)fn_8026C3A4(fn_8026C034(), lbl_80347364, -1);
    char* p = Player0();
    Vec3f v = F(Vec3f, p, 0x64);
    Vec3f* pv = &v;
    float d = fn_8018CF54(v.x * v.x + pv->z * pv->z) * lbl_80347370[0] / t;
    fn_8026BB30(c, 1);
    float u;
    {
        Vec3f q = F(Vec3f, p, 0x34);
        u = c->At(q);
    }
    Vec3f pos = c->Point(u + d);
    fn_802AB5A4(a, b, pos.x);
    fn_802AB5A4(a, b, pos.y);
    fn_802AB5A4(a, b, pos.z);
}

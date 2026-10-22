#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);
int fn_80214620(void*, int);             // camera mode switch
char* fn_8021467C(void*, int);           // camera mode object
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset

extern F32 lbl_80347330[];
void fn_8006DB70(int);
}
static inline void CopyMtx(Mtx33& d, const Mtx33& s) {
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2];
    d.m[3] = s.m[3]; d.m[4] = s.m[4]; d.m[5] = s.m[5];
    d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}
// Camera blend restart after a mode switch (see fn_800240FC).
static inline void CamRestart(char* cam, float k) {
    F(float, cam, 0x8c) = k;
    if (F(int, cam, 0x84)) {
        F(float, cam, 0x8c) = F(float, cam, 0x88);
        F(Vec3f, cam, 0x94) = F(Vec3f, cam, 0x40);
        CopyMtx(F(Mtx33, cam, 0xa0), F(Mtx33, cam, 0x4c));
    }
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
struct Look {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
    virtual Vec3f Point(const Vec3f& off);   // +0x40
};

// Script (x, dy, z): point the player camera (look-at mode 6) at the player's look point
// mirrored about (x, z), raised by dy.
extern "C" void fn_80029C80(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float dy = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    char* p = Player0();
    char* cam = F(char*, p, 0x5bc4);
    float zero = lbl_80347330[0];
    Vec3f v(zero, zero, zero);
    Vec3f* pv = &v;
    v = ((Look*)(p + 0x190))->Point(*pv);
    Vec3f m(x, pv->y, z);
    Vec3f c(x, pv->y, z);
    m = *pv - m;
    v = c - m;
    pv->y += dy;
    if (fn_80214620(cam + 0x70, 6)) CamRestart(cam, zero);
    void* look = F(void*, cam, 0x80);
    fn_80102178(look, p);
    fn_80102158(look, pv);
    fn_8006DB70(2);
}

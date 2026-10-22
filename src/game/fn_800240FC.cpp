#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern F32 lbl_80347150[];
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801D5A28(const char*);          // find object by name
int fn_80214620(void*, int);             // camera mode switch
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };

static inline void CopyMtx(Mtx33& d, const Mtx33& s) {
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2];
    d.m[3] = s.m[3]; d.m[4] = s.m[4]; d.m[5] = s.m[5];
    d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}

// Camera blend restart after a mode switch: blend time = k, and if blending is enabled
// (+0x84), restart from the current position (+0x40) and orientation (+0x4c).
static inline void CamRestart(char* cam, float k) {
    F(float, cam, 0x8c) = k;
    if (F(int, cam, 0x84)) {
        F(float, cam, 0x8c) = F(float, cam, 0x88);
        F(Vec3f, cam, 0x94) = F(Vec3f, cam, 0x40);
        CopyMtx(F(Mtx33, cam, 0xa0), F(Mtx33, cam, 0x4c));
    }
}

// Script (on, x, y, z, name): for every player camera, switch to look-at mode 6 aimed at the
// named object (or the player itself) with offset (x, y, z); off switches back to mode 10.
extern "C" void fn_800240FC(char* a, void* b) {
    int on = fn_802AB650(a, b);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    int own = 0;
    void* tgt = fn_801D5A28(fn_802AB73C(a, b, &own));
    Vec3f v;
    for (int i = 0; i < F(int, F(char*, lbl_80404F64, 0x3a0), 0x10); i++) {
        char* p = ((Globals*)lbl_80404F64)->Get(i);
        char* cam = F(char*, p, 0x5bc4);
        if (on) {
            if (tgt) {
                v.Set(x, y, z);
                char* m = cam + 0x70;
                if (fn_80214620(m, 6)) CamRestart(cam, 0.0f);
                void* look = F(void*, m, 0x10);
                fn_80102178(look, tgt);
                fn_80102158(look, &v);
            } else {
                v.Set(x, y, z);
                char* m = cam + 0x70;
                if (fn_80214620(m, 6)) CamRestart(cam, 0.0f);
                void* look = F(void*, m, 0x10);
                fn_80102178(look, p);
                fn_80102158(look, &v);
            }
        } else {
            if (fn_80214620(cam + 0x70, 10)) CamRestart(cam, 0.0f);
        }
    }
}

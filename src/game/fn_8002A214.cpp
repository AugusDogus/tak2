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

extern F32 lbl_80347340[];
}
static inline void CopyMtx(Mtx33& d, const Mtx33& s) {
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2];
    d.m[3] = s.m[3]; d.m[4] = s.m[4]; d.m[5] = s.m[5];
    d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}
static inline void CamRestart(char* cam, float k) {
    F(float, cam, 0x8c) = k;
    if (F(int, cam, 0x84)) {
        F(float, cam, 0x8c) = F(float, cam, 0x88);
        F(Vec3f, cam, 0x94) = F(Vec3f, cam, 0x40);
        CopyMtx(F(Mtx33, cam, 0xa0), F(Mtx33, cam, 0x4c));
    }
}
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script (x, y, z): point the player camera (look-at mode 6) at the player with offset (x, y, z).
extern "C" void DreamTower__SetStageTwoCamera(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    char* p = Player0();
    char* cam = F(char*, p, 0x5bc4);
    Vec3f v(x, y, z);
    if (fn_80214620(cam + 0x70, 6)) CamRestart(cam, lbl_80347340[0]);
    char* look = CameraList_Find(cam + 0x70, 6);
    fn_80102178(look, p);
    fn_80102158(look, &v);
}

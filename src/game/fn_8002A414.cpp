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

extern const float lbl_80347344[], lbl_80347348[], lbl_8034734C[], lbl_80347350[], lbl_80347354[];
extern const float lbl_80347358[], lbl_8034735C[], lbl_80347360[];
int fn_80288AD0(Vec3f*, int, int, int, float, float, float, float, float, float, float);
void fn_80287D5C(void);
void fn_8010F2C8(char*, float, float, float, Vec3f*);
void fn_8029D624(void*, int);
}
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script (on): start (on) or stop the player's float effect and movement limits.
extern "C" void DreamTower__TurnOnFallingEffect(char* a, void* b) {
    int on = ts_PopInt(a, b);
    char* p = Player0();
    if (on) {
        float z = lbl_80347344[0];
        Vec3f v(z, lbl_80347348[0], z);
        fn_80288AD0(&v, 0, 0, 0, lbl_8034734C[0], z, lbl_80347350[0], lbl_80347354[0], lbl_80347358[0], z, z);
        Vec3f* pp = &F(Vec3f, p, 0x34);
        float y = pp->y;
        fn_8010F2C8(p, z, y - lbl_8034735C[0], y + lbl_8034735C[0], pp);
        fn_8029D624(F(void*, p, 0x80), 0);
    } else {
        fn_80287D5C();
        float z = lbl_80347344[0];
        Vec3f v(z, z, z);
        fn_8010F2C8(p, lbl_80347360[0], z, z, &v);
        fn_8029D624(F(void*, p, 0x80), 1);
    }
}

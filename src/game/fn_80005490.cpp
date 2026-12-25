#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { F32 x, y, z; };
extern "C" {
extern float lbl_80345320[], lbl_80345324[], lbl_80345328[];
extern F32 lbl_80406F88;   // degrees -> radians
void MathUtil__OffsetPointXZByAngle(float, float, void*, void*);   // (target, eye = p+0x18 in r4, angle, radius)
int Camera__TryComputeHeadingBetweenXZPoints(void*, float, float, void*);
void fn_8021428C(void*, void*, void*, int);
}
// Follow camera: eye tracks the subject (+0x10) raised by +0x40 with smoothed height,
// target tracks +0x14 unless locked (+0x44).
extern "C" void fn_80005490(char* p, int b) {
    V3* eye = &F(V3, p, 0x18);
    float oldY = eye->y;
    *eye = F(V3, F(char*, p, 0x10), 0x34);
    eye->y = eye->y + F(float, p, 0x40);
    if (!F(int, p, 0x44)) {
        V3* t = &F(V3, p, 0x24);
        *t = F(V3, F(char*, p, 0x14), 0x34);
        t->y = t->y + F(float, p, 0x40);
    }
    float dy = (eye->y + lbl_80345320[0]) - oldY;
    if (F(float, p, 0x30) != lbl_80345324[0] && !F(int, p, 0x44))
        MathUtil__OffsetPointXZByAngle(F(float, p, 0x30), F(float, p, 0x38), p + 0x24, p + 0x18);
    V3* e = &F(V3, p, 0x18);
    e->y = dy * lbl_80345328[0] + oldY;
    Camera__TryComputeHeadingBetweenXZPoints(p + 0x24, F(float, p, 0x18), e->z, p + 0x34);
    F(float, p, 0x34) = F(float, p, 0x34) * lbl_80406F88;
    fn_8021428C(p + 0x24, e, p + 0x48, b);
}

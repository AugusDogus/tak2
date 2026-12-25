#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern float lbl_80347454[], lbl_80347458[], lbl_8034745C[], lbl_80347460[], lbl_80347464[], lbl_80347468[];
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void fn_800B59C8(char*, Vec3f*);        // object grab point
void fn_8026E158(char*);
void fn_8026E8F4(char*);
float fabsf(float);
}

// Script (object): move the caller's rope end (+0x410 -> +0x1c, +0xc) to 0.2 above the object's
// grab point when it moved; push 2 if the rope is fully paid out (+0x428 + 0.1 > length), 1 if
// it is within 0.37 * slack (+0x438) of it, else 0.
extern "C" void Eagle__AdjustPath(char* a, void* b) {
    Vec3f up;
    Vec3f* pu = &up;
    char* o = ts_PopActor(a, b, 0);
    char* self = F(char*, a, 0xc8);
    char* rp = self + 0x40c;
    char* rope = F(char*, rp, 0x4);
    char* end = F(char*, rope, 0x1c);
    Vec3f* ep = &F(Vec3f, end, 0xc);
    up.x = lbl_80347454[0];
    pu->z = lbl_80347454[0];
    pu->y = lbl_80347458[0];
    Vec3f t;
    fn_800B59C8(o, &t);
    Vec3f d = *ep - t;
    if (d.Length() > lbl_8034745C[0]) {
        *ep = t + *pu * lbl_80347460[0];
        fn_8026E158(rope);
        fn_8026E8F4(rope);
    }
    int r = 0;
    float s = F(float, rp, 0x1c);
    float len = F(float, F(char*, rope, 0x24), 0x14);
    if (s + lbl_80347464[0] > len) r = 2;
    else if (fabsf(len - s) < F(float, rp, 0x2c) * lbl_80347468[0]) r = 1;
    ts_PushInt(a, b, r);
}

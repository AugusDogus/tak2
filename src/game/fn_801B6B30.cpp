#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { extern Vec3f lbl_803D3C88; extern int lbl_80405F18; }
extern "C" Vec3f* fn_801B6B30(char* s, float dt) {
    if (!lbl_80405F18) lbl_80405F18 = 1;
    Vec3f q;
    Vec3f p = F(Vec3f, s, 0xc) + F(Vec3f, s, 0x18) * dt;
    q = p;
    lbl_803D3C88.x = q.x;
    lbl_803D3C88.y = F(float, s, 0x24) * dt * dt * 0.5f + q.y;
    lbl_803D3C88.z = q.z;
    return &lbl_803D3C88;
}

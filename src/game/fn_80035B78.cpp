#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct Quat { F32 x, y, z, w; };
extern "C" {
extern const F32 lbl_8034BAF4[];     // 0.0
extern const F32 lbl_8034BAF8[];     // 1.0
int fn_80038530(char*);
}

// Command type 11: default transform, then finish.
extern "C" int fn_80035B78(char* p) {
    float zero = lbl_8034BAF4[0];
    Vec3f* pos = &F(Vec3f, p, 0x68);
    pos->x = zero;
    pos->y = zero;
    pos->z = zero;
    Quat* rot = &F(Quat, p, 0x74);
    float one = lbl_8034BAF8[0];
    rot->x = zero;
    rot->y = zero;
    rot->z = zero;
    rot->w = one;
    Vec3f* scale = &F(Vec3f, p, 0x84);
    scale->x = one;
    scale->y = one;
    scale->z = one;
    return fn_80038530(p);
}

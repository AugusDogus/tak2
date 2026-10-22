#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct Quat { F32 x, y, z, w; };
extern "C" {
extern const F32 lbl_8034BAC8[];           // 0.0
extern const F32 lbl_8034BACC[];           // 1.0
int fn_80038374(char*, int, int, int); // read next token of the given kind
void fn_8003A498(char*);
int fn_80038620(char*);
int fn_80038530(char*);
}

// Command type 7: flags (fails if they include 0x2000), then default transform and finish.
extern "C" int fn_80035844(char* p) {
    if (!fn_80038374(p, 0x24, -1, -1)) return 0;
    F(unsigned, p, 0x130) |= F(unsigned, p, 0x1a0);
    if (F(unsigned, p, 0x130) & 0x2000) return 0;
    fn_8003A498(p);
    if (!fn_80038620(p)) return 0;
    float zero = lbl_8034BAC8[0];
    Vec3f* pos = &F(Vec3f, p, 0x68);
    pos->x = zero;
    pos->y = zero;
    pos->z = zero;
    Quat* rot = &F(Quat, p, 0x74);
    float one = lbl_8034BACC[0];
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

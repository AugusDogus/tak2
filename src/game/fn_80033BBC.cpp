#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_8034BA6C[];   // 3.39e38 (no limit)
extern F32 lbl_8034BA70[];   // 0.0
}

// Reset the record state; a full reset (or one without a kept buffer, flag 0x100) also drops
// the buffer pointer, otherwise only flags 0x300 are kept.
extern "C" void fn_80033BBC(char* p, int full) {
    F(float, p, 0x114) = lbl_8034BA6C[0];
    F(unsigned char, p, 0x58) = 0xff;
    F(int, p, 0x20) = 0;
    F(int, p, 0x4) = 0;
    F(int, p, 0x18) = 0;
    F(int, p, 0xc) = -1;
    F(int, p, 0x10) = -1;
    F(int, p, 0x14) = 0;
    F(int, p, 0x1c) = 0;
    F(int, p, 0x218) = 0;
    F(int, p, 0x210) = 0;
    F(int, p, 0x50) = 0;
    F(int, p, 0x54) = 0;
    Vec3f* v = &F(Vec3f, p, 0x5c);
    float z = lbl_8034BA70[0];
    v->x = z;
    v->y = z;
    v->z = z;
    if (full || !(F(unsigned int, p, 0x130) & 0x100)) {
        F(int, p, 0x214) = 0;
        F(int, p, 0x130) = 0;
    } else {
        F(unsigned int, p, 0x130) &= 0x300;
    }
}

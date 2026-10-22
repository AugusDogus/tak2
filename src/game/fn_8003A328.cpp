#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" int fn_80038374(char*, int, int, int);   // read next token of the given kind

// Read a rotation (four floats) into +0x74 and flag it (0x80000000).
extern "C" int fn_8003A328(char* p) {
    if (!fn_80038374(p, 0x18, -1, -1)) return 0;
    F(float, p, 0x74) = F(float, p, 0x1a4);
    Vec4f* v = &F(Vec4f, p, 0x74);
    if (!fn_80038374(p, 0x19, -1, -1)) return 0;
    v->y = F(float, p, 0x1a4);
    if (!fn_80038374(p, 0x1a, -1, -1)) return 0;
    v->z = F(float, p, 0x1a4);
    if (!fn_80038374(p, 0x1b, -1, -1)) return 0;
    v->w = F(float, p, 0x1a4);
    F(unsigned, p, 0x130) |= 0x80000000;
    return 1;
}

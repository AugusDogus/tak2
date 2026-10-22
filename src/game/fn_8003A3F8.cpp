#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" int fn_80038374(char*, int, int, int);   // read next token of the given kind

// Read a scale (three floats) into +0x84.
extern "C" int fn_8003A3F8(char* p) {
    if (!fn_80038374(p, 0x18, -1, -1)) return 0;
    F(float, p, 0x84) = F(float, p, 0x1a4);
    Vec3f* v = &F(Vec3f, p, 0x84);
    if (!fn_80038374(p, 0x19, -1, -1)) return 0;
    v->y = F(float, p, 0x1a4);
    if (!fn_80038374(p, 0x1a, -1, -1)) return 0;
    v->z = F(float, p, 0x1a4);
    return 1;
}

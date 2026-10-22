#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" void fn_80217520(char* p, const Vec3f& v) { F(Vec3f, p, 0x2c) = v; F(int, p, 0x10) = 0x1; }

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" void fn_802174F8(char* p, const Vec3f& v) { F(Vec3f, p, 0x20) = v; F(int, p, 0x10) = 0; }

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" void Voice3D__SetStaticPosition(char* p, const Vec3f& v) { F(Vec3f, p, 0x58) = v; F(int, p, 0x70) = 0; }

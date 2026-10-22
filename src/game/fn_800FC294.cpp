#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_800FC294(char* p, Vec3f* a, Vec3f* b) { Vec3f d; Vec3f t = *b - *a; d = t; PORT_F(F32, p, 0xcc) = -d.Length(); }

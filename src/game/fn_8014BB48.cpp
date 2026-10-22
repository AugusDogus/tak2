#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_8014BCF0(char*);
extern "C" void fn_8014BB48(char* p) { char* g = PORT_F(GP(char), p, 0); Vec3f v = *(Vec3f*)(p + 0x230) * *(Mtx33*)(g + 0x40); *(Vec3f*)(g + 0x64) += v; PORT_F(S32, p, 0x104) = 0; fn_8014BCF0(p); }

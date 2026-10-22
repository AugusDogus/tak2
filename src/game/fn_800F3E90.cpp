#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_800F3E90(char* p, Vec3f* out) { *out = *(Vec3f*)(p + 0x5fc) * *(Mtx33*)(p + 0x40) + *(Vec3f*)(p + 0x34); }

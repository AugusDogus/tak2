#include "port/types.h"
#include "math/vec.h"
extern "C" Vec3f fn_80183F5C(const char* x, const Vec3f& v) {
    return *(const Vec3f*)(x + 0x46c) + v * *(const Mtx33*)(x + 0x478);
}

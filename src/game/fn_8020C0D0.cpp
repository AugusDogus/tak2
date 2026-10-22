#include "port/types.h"
#include "math/vec.h"
extern "C" Vec3f fn_8020C0D0(const char* x, const Vec3f& v) {
    return *(const Vec3f*)(x + 0x34) + v * *(const Mtx33*)(x + 0x40);
}

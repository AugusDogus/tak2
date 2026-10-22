#include "port/types.h"
#include "math/vec.h"
extern "C" Vec3f fn_8020C1E4(const char* x, const Vec3f& v) {
    return v * *(const Mtx33*)(x + 0x40);
}

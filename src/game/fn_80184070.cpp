#include "port/types.h"
#include "math/vec.h"
extern "C" Vec3f fn_80184070(const char* x, const Vec3f& v) {
    return v * *(const Mtx33*)(x + 0x478);
}

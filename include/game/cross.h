#ifndef GAME_CROSS_H
#define GAME_CROSS_H
#include "math/vec.h"
// Cross product in the operand order the original uses (matches fn_8000C024, fn_801B0D30).
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    return Vec3f(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y);
}
#endif

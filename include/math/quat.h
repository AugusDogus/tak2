#ifndef MATH_QUAT_H
#define MATH_QUAT_H

#include "math/mtx.h"

struct Quat;

extern "C" {
// Library functions that the inline members call.
void fn_8020F138(Quat* q);                    // identity
int fn_8020F15C(Quat* q);                     // normalise; 0 when the length is about zero
void fn_8020F814(const Mtx44* m, Quat* q);    // from a rotation matrix
void fn_8020FA64(Quat* q, Mtx44* m);          // to a rotation matrix; normalises q
}

// Quaternion, w last (descriptive name).
struct Quat {
    F32 x, y, z, w;

    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    // Returns itself by value: the copy is a dead store in the caller (proved by fn_800386BC).
    Quat SetCopy(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; return *this; }
    // Copies float by float; a plain assignment copies words.
    void Assign(const Quat& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
    void SetXYZ(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    // x, y, z as a vector. Axis copies it as words.
    Vec3f& V() { return *(Vec3f*)(void*)this; }
    const Vec3f& V() const { return *(const Vec3f*)(const void*)this; }
    Vec3f Axis() const { return V(); }

    Quat SetIdentity() { fn_8020F138(this); return *this; }
    Quat Normalize() { fn_8020F15C(this); return *this; }
    void Set(const Mtx33& r) { PORT_TEMP0(Mtx44, t); t.Set(r); fn_8020F814(&t, this); }
    Mat33 Matrix() { Mat33 r; PORT_TEMP0(Mtx44, t); fn_8020FA64(this, &t); r.Set(t); return r; }
};
SIZE_CHECK(Quat, 0x10);

#endif

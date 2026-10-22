#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F8C;              // radians -> degrees
extern const F32 lbl_8034BBA4[];      // 1.0
void fn_8020F25C(void*, float, float, float);   // quaternion from Euler angles (degrees)
}
struct Quat {
    F32 x, y, z, w;
    Quat Set(float ax, float ay, float az, float aw) {
        x = ax;
        y = ay;
        z = az;
        w = aw;
        return *this;
    }
};

// Set the rotation from Euler angles (radians): as a quaternion when flag 8 is set, else
// stored raw with w = 1.
extern "C" void fn_800386BC(char* p, Vec3f* a) {
    if (F(unsigned, p, 0x130) & 8) {
        fn_8020F25C(p + 0x74, a->x * lbl_80406F8C, a->y * lbl_80406F8C, a->z * lbl_80406F8C);
    } else {
        F(Quat, p, 0x74).Set(a->x, a->y, a->z, lbl_8034BBA4[0]);
    }
}

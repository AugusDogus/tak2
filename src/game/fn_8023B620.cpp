#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct M3 {
    F32 m[9];
    M3() {}
    M3& operator=(const M3& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Ob {
    char d[0x30];
    VS8(f0)
    VS8(f1)
    VS1(f2)
    virtual void s17();
    VS2(f3)
    virtual void s20();
};
struct Ob2 : Ob { Vec3f pos; M3 rot; Vec3f vel, spin; };
// Places the object: position and rotation, both speeds cleared, then the two update virtuals.
extern "C" void fn_8023B620(Ob2* o, const Vec3f* pos, const M3* rot)
{
    o->pos = *pos;
    o->rot = *rot;
    Zero(o->vel);
    Zero(o->spin);
    o->s17();
    o->s20();
}

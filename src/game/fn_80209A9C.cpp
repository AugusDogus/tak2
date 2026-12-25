#include "math/vec.h"
struct O {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x250 - 0x64]; S32 f250; char pad254[0x270 - 0x254];
    S32 f270; char pad274[0x27c - 0x274]; Vec3f world; Vec3f local;
    void Xf(Vec3f& d, const Vec3f& v) const { d = v * rot + pos; }
};
extern "C" void fn_80206C10(O* o, float);
extern "C" void fn_80209A9C(O* o, float dt)
{
    if (o->f250) {
        fn_80206C10(o, dt);
        if (o->f270 == 0) o->Xf(o->world, o->local);

    }
}

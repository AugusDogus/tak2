#include "port/types.h"
#include "math/vec.h"
struct Material { char pad[0x10]; F32 mass; };
struct Leaf {
    S32 mtx;
    GP(Material) mat;
    Vec3f force0, torque0;
    Vec3f pos;
    F32 rot[9];
    Vec3f vel;
    Vec3f f5c;
    Vec3f force, torque;
    char pad[0xa4 - 0x80];
    Vec3f spin;
};
extern "C" {
extern F32 lbl_80405960;
extern F32 lbl_80405964;
extern Vec3f lbl_803E7434;
}
extern "C" void fn_802F46E0(Leaf* o, float) {
    o->force = o->force0;
    o->torque = o->torque0;
    o->force += o->vel * lbl_80405960;
    o->torque += o->spin * lbl_80405964;
    o->force += lbl_803E7434 * o->mat->mass;
}

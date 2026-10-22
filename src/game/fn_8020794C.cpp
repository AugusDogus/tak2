#include "port/types.h"
#include "math/vec.h"
struct O { char pad[0x34]; Vec3f p; };
extern "C" float lbl_8037DC4C[];
extern "C" void fn_8020794C(O* o, Vec3f* p, Vec3f* out) {
    Vec3f d = o->p - *p;
    *out = d;
    float l = out->Length();
    *out *= lbl_8037DC4C[0] / l;
}

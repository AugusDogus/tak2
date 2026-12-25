#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct O {
    char pad[0x10];
    S32 mode;
    Vec3f pos, dir, target;
    Vec3f up;
};
extern "C" void fn_8021428C(Vec3f* pos, Vec3f* target, Vec3f* up, void* out);
// Builds the view matrix from the position and either the direction or the target point.
extern "C" void fn_802173FC(O* o, void* out)
{
    Vec3f look;
    switch (o->mode) {
    case 0:
        look = o->pos;
        look += o->dir;
        break;
    case 1:
        look = o->target;
        break;
    }
    fn_8021428C(&o->pos, &look, &o->up, out);
}

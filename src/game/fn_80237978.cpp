// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
struct Vec3f {
    F32 x, y, z;
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
extern "C" {
extern S8 lbl_80405FB4, lbl_80405FB5, lbl_80405FB6;
extern Vec3f lbl_803D56AC[8];            // cube corners (+-1), x varying fastest
}
// Static initialisation of the cube corner table and three -1 bytes, priority 0xffff.
extern "C" void fn_80237978(int init, int prio)
{
    if (prio == 0xffff && init) {
        lbl_80405FB4 = -1;
        lbl_80405FB5 = -1;
        lbl_80405FB6 = -1;
        Vec3f* v = lbl_803D56AC;
        v->Set(1.0f, 1.0f, 1.0f);
        v++;
        v->Set(-1.0f, 1.0f, 1.0f);
        v++;
        v->Set(1.0f, -1.0f, 1.0f);
        v++;
        v->Set(-1.0f, -1.0f, 1.0f);
        v++;
        v->Set(1.0f, 1.0f, -1.0f);
        v++;
        v->Set(-1.0f, 1.0f, -1.0f);
        v++;
        v->Set(1.0f, -1.0f, -1.0f);
        v++;
        v->Set(-1.0f, -1.0f, -1.0f);
    }
}

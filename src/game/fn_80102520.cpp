#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_803D5278[];           // frame time
struct Cam {
    char p0[0x20];
    Vec3f look, eye;
    char p38[4];
    Vec3f wantLook, wantEye;
    char p54[0x44];
    Vec3f eyeVel, lookVel;
    S32 done;
};
// Camera transition step: the look-at point and the eye each move with their velocity towards their goals and
// snap when within 0.5; done is set once both arrived.
extern "C" void fn_80102520(Cam* s)
{
    if (s->done)
        return;
    int a = 0, b = 0;
    if (!((s->look - s->wantLook).Length() >= 0.5f)) {
        s->look = s->wantLook;
        a = 1;
    } else
        s->look += s->lookVel * lbl_803D5278[0];
    if (!((s->eye - s->wantEye).Length() >= 0.5f)) {
        s->eye = s->wantEye;
        b = 1;
    } else
        s->eye += s->eyeVel * lbl_803D5278[0];
    if (a && b)
        s->done = 1;
}

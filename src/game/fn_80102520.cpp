// ppcdiff-run: PPC_POKE=a1+0xb0=0
// ppcdiff-run: PPC_POKE=a1+0xb0=1
// ppcdiff-run: PPC_POKE=a1+0xb0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_POKE=a1+0xb0=0,a1+0x20=0x3f800000,a1+0x24=0x40000000,a1+0x28=0x40400000,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0x40400000,a1+0x2c=0x3f800000,a1+0x30=0x40000000,a1+0x34=0x40400000,a1+0x48=0x3f800000,a1+0x4c=0x40000000,a1+0x50=0x40400000
// ppcdiff-run: PPC_POKE=a1+0xb0=0,a1+0x20=0x3f800000,a1+0x24=0x40000000,a1+0x28=0x40400000,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0x40400000,a1+0x2c=0x41200000,a1+0x30=0x40000000,a1+0x34=0x40400000,a1+0x48=0x3f800000,a1+0x4c=0x40000000,a1+0x50=0x40400000
// ppcdiff-run: PPC_POKE=a1+0xb0=0,a1+0x20=0x41200000,a1+0x24=0x40000000,a1+0x28=0x40400000,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0x40400000,a1+0x2c=0x3f800000,a1+0x30=0x40000000,a1+0x34=0x40400000,a1+0x48=0x3f800000,a1+0x4c=0x40000000,a1+0x50=0x40400000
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

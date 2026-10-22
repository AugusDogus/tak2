#include "port/types.h"
extern "C" {
extern const F32 lbl_8037B094[];
extern const F32 lbl_8037B098[];
int fn_801C09A4(void* a, void* out, float f1, float f2);
int fn_801C0BD0(void* a, int b, void* out, float f1, float f2);
void fn_801C0E08(void* h, float f1, float f2);
}
// Start a looping sound a (optionally variant `which`); sets its volume to vol and returns the handle (0 on failure).
extern "C" void* fn_801CA2A8(void* self, void* a, int which, float f1, float vol)
{
    void* h;
    int ok;
    if (which == 0) ok = fn_801C09A4(a, &h, f1, lbl_8037B094[0]);
    else ok = fn_801C0BD0(a, which, &h, f1, lbl_8037B094[0]);
    void* r;
    if (ok) {
        fn_801C0E08(h, vol, lbl_8037B098[0]);
        r = h;
    } else
        r = 0;
    return r;
}

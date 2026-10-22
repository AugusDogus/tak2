#include "port/types.h"
extern "C" {
extern F32 lbl_803D527C[];
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the global value lbl_803D527C.
extern "C" void fn_801DF52C(char* o, int ch)
{
    fn_802AB5A4(o, ch, lbl_803D527C[0]);
}

#include "port/types.h"
extern "C" {
extern F32 lbl_803D527C[];
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the global value lbl_803D527C.
extern "C" void GetGameSeconds(char* o, int ch)
{
    ts_PushFloat(o, ch, lbl_803D527C[0]);
}

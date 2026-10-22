#include "port/types.h"
extern "C" {
extern S32 lbl_80405780;
int fn_801CE3A8(int g, int a, int b);
void fn_802577F0(void* o, int i);
}
// Looks up the index (clamped to 0) and forwards it.
extern "C" void fn_80248C88(char* o, int a)
{
    int i = fn_801CE3A8(lbl_80405780, a, -1);
    if (i < 0) i = 0;
    fn_802577F0(o, i);
}

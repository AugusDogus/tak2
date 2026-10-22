#include "port/types.h"
extern "C" {
extern S32 lbl_80405750;
int fn_802AB650(void* o, int ch);
int fn_8021D2EC(int g, int v, int flag);
}
// Calls fn_8021D2EC with the global, the channel value and flag 0.
extern "C" int fn_801E0A80(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    return fn_8021D2EC(lbl_80405750, v, 0);
}

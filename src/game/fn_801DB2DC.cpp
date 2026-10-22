#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_8027734C(void* o, int flag);
}
// Calls fn_8027734C with the owner and the channel value as a flag.
extern "C" void fn_801DB2DC(void* o, int ch)
{
    int flag = fn_802AB650(o, ch) != 0;
    fn_8027734C(o, flag);
}

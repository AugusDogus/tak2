#include "port/types.h"
extern "C" {
extern char lbl_803D5610[];
void fn_8002E9AC(void* p, int v);
}
// Calls fn_8002E9AC on the global with 2.
extern "C" void fn_802101E8(void)
{
    fn_8002E9AC(lbl_803D5610, 2);
}

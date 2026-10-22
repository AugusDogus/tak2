#include "port/types.h"
extern "C" {
extern char lbl_803D55F4[];
void fn_801E1C5C(char*);
}
// Static initialisation of one global, priority 0xffff.
extern "C" void fn_8020BE48(int init, int prio)
{
    if (prio == 0xffff && init) fn_801E1C5C(lbl_803D55F4);
}

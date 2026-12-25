#include "port/types.h"
extern "C" {
extern char lbl_803D5610[];
void CastQuery_dtor_a(void* p, int v);
}
// Calls CastQuery_dtor_a on the global with 2.
extern "C" void fn_802101E8(void)
{
    CastQuery_dtor_a(lbl_803D5610, 2);
}

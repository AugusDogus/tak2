#include "port/types.h"
struct G { char pad[0xc]; GP(void) head; };
extern "C" {
extern G lbl_803D6EAC;
void fn_8028A8A4(void*);
}
extern "C" void fn_80287D5C(void)
{
    while (lbl_803D6EAC.head) fn_8028A8A4(lbl_803D6EAC.head);
}

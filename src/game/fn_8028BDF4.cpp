#include "port/types.h"
struct G { char pad[0x14]; GP(void) head; };
extern "C" {
extern G lbl_803D6F24;
void fn_8028BEF8(void*);
}
extern "C" void fn_8028BDF4(void)
{
    while (lbl_803D6F24.head) fn_8028BEF8(lbl_803D6F24.head);
}

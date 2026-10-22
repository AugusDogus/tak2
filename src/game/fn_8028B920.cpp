#include "port/types.h"
struct G { char pad[0x14]; GP(void) head; };
extern "C" {
extern G lbl_803D6EE4;
void fn_8028BA24(void*);
}
extern "C" void fn_8028B920(void)
{
    while (lbl_803D6EE4.head) fn_8028BA24(lbl_803D6EE4.head);
}

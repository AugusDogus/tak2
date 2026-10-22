#include "port/types.h"
struct R { char pad[0x38]; S32 arg; };
struct G { char pad[0x14]; GP(R) head; };
extern "C" {
extern G lbl_803D6224;
void fn_8028B01C(int);
}
extern "C" void fn_8028B0A0(void)
{
    while (lbl_803D6224.head) fn_8028B01C(lbl_803D6224.head->arg);
}

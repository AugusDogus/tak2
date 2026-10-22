#include "port/types.h"
struct R { char pad[0x18]; S32 handle; };
struct G { char pad[0x18]; GP(R) head; };
extern "C" {
extern G lbl_803D6F84;
void fn_8029F9D8(int);
}
extern "C" void fn_8029FAA4(void)
{
    while (lbl_803D6F84.head) fn_8029F9D8(lbl_803D6F84.head->handle);
}

#include "port/types.h"
struct G { GP(void) head; S32 pad[2]; GP(void) head2; };
extern "C" {
extern G lbl_803D61E8;
void fn_8028734C(void*);
}
extern "C" void fn_802844B8(void)
{
    while (lbl_803D61E8.head2) fn_8028734C(lbl_803D61E8.head2);
}

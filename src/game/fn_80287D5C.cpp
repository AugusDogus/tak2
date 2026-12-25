#include "port/types.h"
struct G { char pad[0xc]; GP(void) head; };
extern "C" {
extern G lbl_803D6EAC;
void WindMgr__FreeEntry(void*);
}
extern "C" void fn_80287D5C(void)
{
    while (lbl_803D6EAC.head) WindMgr__FreeEntry(lbl_803D6EAC.head);
}

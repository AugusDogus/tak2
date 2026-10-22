#include "port/types.h"
struct N { char pad[0xa0]; S32 h; };
struct G { char pad[0x10]; GP(N) head; };
extern "C" { extern G lbl_803D6F58; void fn_80298928(int); }
extern "C" void fn_80298990(void)
{
    while (lbl_803D6F58.head) fn_80298928(lbl_803D6F58.head->h);
}

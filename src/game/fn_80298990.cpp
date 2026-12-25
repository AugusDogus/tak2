#include "port/types.h"
struct N { char pad[0xa0]; S32 h; };
struct G { char pad[0x10]; GP(N) head; };
extern "C" { extern G lbl_803D6F58; void ReflectionMgr__FreeEntry(int); }
extern "C" void ReflectionMgr__FreeAll(void)
{
    while (lbl_803D6F58.head) ReflectionMgr__FreeEntry(lbl_803D6F58.head->h);
}

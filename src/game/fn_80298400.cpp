#include "port/types.h"
struct N { GP(N) next; char pad[0x9c]; S32 flag; };
extern "C" {
extern GP(N) lbl_803D6F5C[];
extern S32 lbl_803D6F7C[];
void ReflectionMgr__FreeAll(void);
}
extern "C" void ReflectionMgr__Reset(void)
{
    ReflectionMgr__FreeAll();
    for (N* p = lbl_803D6F5C[0]; p; p = p->next) p->flag = 0;
    lbl_803D6F7C[0] = 1;
}

#include "port/types.h"
struct N { GP(N) next; char pad[0x9c]; S32 flag; };
extern "C" {
extern GP(N) lbl_803D6F5C[];
extern S32 lbl_803D6F7C[];
void fn_80298990(void);
}
extern "C" void fn_80298400(void)
{
    fn_80298990();
    for (N* p = lbl_803D6F5C[0]; p; p = p->next) p->flag = 0;
    lbl_803D6F7C[0] = 1;
}

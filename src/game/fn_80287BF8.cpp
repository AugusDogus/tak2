#include "port/types.h"
struct N { S32 a; S32 flag; char pad[0x7c]; GP(N) next; };
struct G { GP(N) head; char pad[0x20]; S32 i24; S16 s28; S16 pad2; char pad3[0x8]; S32 i34; };
extern "C" {
extern G lbl_803D6EAC;
void fn_80287D5C(void);
}
extern "C" void WindMgr__Reset(void)
{
    fn_80287D5C();
    N* p = lbl_803D6EAC.head;
    G* g = &lbl_803D6EAC;
    g->s28 = -0x7000;
    g->i34 = 0;
    g->i24 = 0;
    for (; p; p = p->next) p->flag = 0;
}

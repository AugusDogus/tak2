#include "port/types.h"
struct N { char pad[8]; U16 id; char pad2[0x7a]; GP(N) next; };
extern "C" {
extern GP(N) lbl_803D6EB8[];
void WindMgr__FreeEntry(void*);
}
extern "C" void WindMgr__FreeGroup(int a)
{
    N* n = lbl_803D6EB8[0];
    while (n) {
        N* cur = n;
        n = n->next;
        if (cur->id == a) WindMgr__FreeEntry(cur);
    }
}

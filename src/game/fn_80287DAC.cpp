#include "port/types.h"
struct N { char pad[8]; U16 id; char pad2[0x7a]; GP(N) next; };
extern "C" {
extern GP(N) lbl_803D6EB8[];
void fn_8028A8A4(void*);
}
extern "C" void fn_80287DAC(int a)
{
    N* n = lbl_803D6EB8[0];
    while (n) {
        N* cur = n;
        n = n->next;
        if (cur->id == a) fn_8028A8A4(cur);
    }
}

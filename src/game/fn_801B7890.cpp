#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "game/ilist.h"
// Link `count` nodes of `stride` bytes starting at p into a list.
extern "C" void fn_801B7890(IList* l, char* p, int count, int stride)
{
    for (int i = 0; i < count; i++) {
        if (i == 0) {
            l->head = p;
            l->Prev(p) = 0;
            l->Next(p) = p + stride;
        } else if (i == count - 1) {
            l->tail = p;
            l->Prev(p) = p - stride;
            l->Next(p) = 0;
        } else {
            l->Prev(p) = p - stride;
            l->Next(p) = p + stride;
        }
        p += stride;
    }
}

#include "port/types.h"
#include "game/ilist.h"
extern "C" void IntrusiveList__Remove(IList*, char*);
extern "C" char* fn_801B79A8(IList* l) {
    char* n = l->head;
    if (!n) return 0;
    IntrusiveList__Remove(l, n);
    return n;
}

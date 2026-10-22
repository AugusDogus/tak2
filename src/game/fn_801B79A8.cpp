#include "port/types.h"
#include "game/ilist.h"
extern "C" void fn_801B791C(IList*, char*);
extern "C" char* fn_801B79A8(IList* l) {
    char* n = l->head;
    if (!n) return 0;
    fn_801B791C(l, n);
    return n;
}

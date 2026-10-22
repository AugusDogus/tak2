#include "port/types.h"
#include "game/slist.h"
extern "C" void fn_801BBB44(SList*, char*);
extern "C" char* fn_801BBBB8(SList* l) {
    char* n = l->head;
    if (!n) return 0;
    fn_801BBB44(l, n);
    return n;
}

#include "port/types.h"
#include "game/slist.h"
extern "C" void SList__Remove(SList*, char*);
extern "C" char* fn_801BBBB8(SList* l) {
    char* n = l->head;
    if (!n) return 0;
    SList__Remove(l, n);
    return n;
}

#include "port/types.h"
#include "game/slist.h"
struct L : SList {
    void Push(char* n) {
        Next(n) = head;
        head = n;
        if (!tail) tail = n;
    }
};
extern "C" void fn_801BBC00(L* l, char* n) { l->Push(n); }

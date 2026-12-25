#include "port/types.h"
#include "game/ilist.h"
struct L : IList {
    void PushHead(char* n) {
        Next(n) = head;
        if (head) Prev(Next(n)) = n;
        Prev(n) = 0;
        head = n;
        if (!tail) tail = n;
    }
};
extern "C" void IntrusiveList__PushFront(L* l, char* n) { l->PushHead(n); }

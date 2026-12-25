#include "port/types.h"
#include "game/ilist.h"
struct L : IList {
    void Remove(char* n) {
        if (head == n) {
            head = Next(n);
            if (head) Prev(head) = 0;
        } else {
            Next(Prev(n)) = Next(n);
        }
        if (tail == n) {
            tail = Prev(n);
            if (tail) Next(tail) = 0;
        } else {
            Prev(Next(n)) = Prev(n);
        }
    }
};
extern "C" void IntrusiveList__Remove(L* l, char* n) { l->Remove(n); }

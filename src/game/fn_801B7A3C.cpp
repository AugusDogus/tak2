#include "port/types.h"
#include "game/ilist.h"
struct L : IList {
    void Swap(char* a, char* b) {
        Prev(b) = Prev(a);
        if (Prev(b)) Next(Prev(b)) = b; else head = b;
        Next(a) = Next(b);
        if (Next(a)) Prev(Next(a)) = a; else tail = a;
        Next(b) = a;
        Prev(a) = b;
    }
};
extern "C" void IntrusiveList__InsertBefore(L* l, char* a, char* b) { l->Swap(a, b); }

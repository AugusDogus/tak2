#include "port/types.h"
#include "game/slist.h"
struct L : SList {
    void Push(char* n) {
        Next(n) = head;
        head = n;
        if (!tail) tail = n;
    }
};
extern "C" void SList__PushFront(L* l, char* n) { l->Push(n); }

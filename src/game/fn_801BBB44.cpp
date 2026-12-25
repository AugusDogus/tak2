// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct List {
    GP(char) head;
    S32 link;                            // offset of the next pointer in a node
    GP(char) last;
} List;
}
#define NEXT(n) PORT_F(GP(char), n, list->link)
// Unlink node from the singly linked list.
extern "C" void SList__Remove(List* list, char* node)
{
    char* n = list->head;
    if (n == node) {
        list->head = NEXT(node);
        if (list->last == node)
            list->last = 0;
    } else {
        char* prev = n;
        n = NEXT(prev);
        while (n != node && n != 0) {
            prev = n;
            n = NEXT(prev);
        }
        if (n != node)
            return;
        if (list->last == node)
            list->last = prev;
        NEXT(prev) = NEXT(node);
    }
}

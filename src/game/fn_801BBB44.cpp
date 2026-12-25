// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000000,0x81000004=0x10,0x81000008=0x82000000,0x82000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000000,0x81000004=0x10,0x81000008=0x82000100,0x82000010=0x82000100
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000100,0x81000004=0x10,0x81000008=0x82000000,0x82000110=0x82000000,0x82000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000100,0x81000004=0x10,0x81000008=0x82000200,0x82000110=0x82000000,0x82000010=0x82000200
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x82000100,0x81000004=0x10,0x81000008=0x82000100,0x82000110=0
// ppcdiff-run: PPC_ARGS=a2=0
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
extern "C" void fn_801BBB44(List* list, char* node)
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

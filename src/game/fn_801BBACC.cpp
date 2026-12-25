// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

// Links an array of `count` elements into a singly linked list; list = {head, offset of next, tail}.
struct SList { GP(char) head; S32 nextOff; GP(char) tail; };
extern "C" void fn_801BBACC(SList* list, char* p, int count, int stride) {
    for (int i = 0; i < count; i++) {
        char* next;
        if (i == 0) {
            list->head = p;
            if (i == count - 1) {
                next = p + stride;
                PORT_F(S32, p, list->nextOff) = i;
            } else {
                goto link;
            }
        } else if (i == count - 1) {
            next = p + stride;
            PORT_F(S32, p, list->nextOff) = 0;
            list->tail = p;
        } else {
link:
            char* n = p + stride;
            PORT_F(GP(char), p, list->nextOff) = n;
            next = n;
        }
        p = next;
    }
}

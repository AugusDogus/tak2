#ifndef GAME_ILIST_H
#define GAME_ILIST_H
#include "port/types.h"
// Intrusive doubly linked list: the next/prev link words live at byte offsets nextOff/prevOff
// inside each node (fn_801B7890..IntrusiveList__InsertBefore).
struct IList {
    GP(char) head; GP(char) tail; S32 nextOff; S32 prevOff;
    GP(char)& Next(char* n) { return *(GP(char)*)(n + nextOff); }
    GP(char)& Prev(char* n) { return *(GP(char)*)(n + prevOff); }
};
#endif

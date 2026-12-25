#ifndef GAME_SLIST_H
#define GAME_SLIST_H
#include "port/types.h"
// Intrusive singly linked list: link word at byte offset nextOff inside each node
// (SList__LinkArray..SList__PushFront). head at +0, nextOff at +4, tail at +8.
struct SList {
    GP(char) head; S32 nextOff; GP(char) tail;
    GP(char)& Next(char* n) { return *(GP(char)*)(n + nextOff); }
};
#endif

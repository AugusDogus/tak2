// Doubly linked lists whose link words are at an offset inside the nodes.
#include "game/functions.h"
#include "game/list.h"

extern "C" {
void IntrusiveList__Init(void* self, int nextOff, int prevOff) {
    IntrusiveList* list = (IntrusiveList*)self;
    list->head = 0;
    list->tail = 0;
    list->nextOff = nextOff;
    list->prevOff = prevOff;
}

// Makes the list out of an array of `count` nodes of `stride` bytes. Wrong for one node: it gets a next node, the list no tail.
void IntrusiveList__LinkArray(void* self, void* nodes, int count, int stride) {
    IntrusiveList* list = (IntrusiveList*)self;
    char* node = (char*)nodes;
    for (int i = 0; i < count; i++) {
        if (i == 0) {
            list->head = node;
            list->Prev(node) = 0;
            list->Next(node) = node + stride;
        } else if (i == count - 1) {
            list->tail = node;
            list->Prev(node) = node - stride;
            list->Next(node) = 0;
        } else {
            list->Prev(node) = node - stride;
            list->Next(node) = node + stride;
        }
        node += stride;
    }
}

void IntrusiveList__Remove(void* self, void* item) {
    IntrusiveList* list = (IntrusiveList*)self;
    char* node = (char*)item;
    if (list->head == node) {
        list->head = list->Next(node);
        if (list->head) list->Prev(list->head) = 0;
    } else {
        list->Next(list->Prev(node)) = list->Next(node);
    }
    if (list->tail == node) {
        list->tail = list->Prev(node);
        if (list->tail) list->Next(list->tail) = 0;
    } else {
        list->Prev(list->Next(node)) = list->Prev(node);
    }
}

// Takes the first node out; 0 if the list is empty.
void* IntrusiveList__PopFront(void* self) {
    IntrusiveList* list = (IntrusiveList*)self;
    char* node = list->head;
    if (!node) return 0;
    IntrusiveList__Remove(list, node);
    return node;
}

void IntrusiveList__PushFront(void* self, void* item) {
    IntrusiveList* list = (IntrusiveList*)self;
    char* node = (char*)item;
    list->Next(node) = list->head;
    if (list->head) list->Prev(list->Next(node)) = node;
    list->Prev(node) = 0;
    list->head = node;
    if (!list->tail) list->tail = node;
}

// Swaps two neighbours: `node`, which follows `at`, is moved in front of it.
void IntrusiveList__InsertBefore(void* self, void* before, void* item) {
    IntrusiveList* list = (IntrusiveList*)self;
    char* node = (char*)item;
    char* at = (char*)before;
    list->Prev(node) = list->Prev(at);
    if (list->Prev(node)) list->Next(list->Prev(node)) = node;
    else list->head = node;
    list->Next(at) = list->Next(node);
    if (list->Next(at)) list->Prev(list->Next(at)) = at;
    else list->tail = at;
    list->Next(node) = at;
    list->Prev(at) = node;
}
}

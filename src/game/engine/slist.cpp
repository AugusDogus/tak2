// Singly linked lists whose link word is at an offset inside the nodes.
#include "game/functions.h"
#include "game/list.h"

extern "C" {
void SList__Init(void* self, int nextOff) {
    SList* list = (SList*)self;
    list->head = 0;
    list->tail = 0;
    list->nextOff = nextOff;
}

// Makes the list out of an array of `count` nodes of `stride` bytes. A list of one node gets no tail.
void SList__LinkArray(void* self, void* nodes, int count, int stride) {
    SList* list = (SList*)self;
    char* node = (char*)nodes;
    for (int i = 0; i < count; i++) {
        if (i == 0) {
            list->head = node;
            if (i == count - 1) list->Next(node) = 0;
            else list->Next(node) = node + stride;
        } else if (i == count - 1) {
            list->Next(node) = 0;
            list->tail = node;
        } else {
            list->Next(node) = node + stride;
        }
        node += stride;
    }
}

// Does nothing if the node is not in the list.
void SList__Remove(void* self, void* item) {
    SList* list = (SList*)self;
    char* node = (char*)item;
    char* n = list->head;
    if (n == node) {
        list->head = list->Next(node);
        if (list->tail == node) list->tail = 0;
    } else {
        char* prev = n;
        n = list->Next(prev);
        while (n != node && n != 0) {
            prev = n;
            n = list->Next(prev);
        }
        if (n != node) return;
        if (list->tail == node) list->tail = prev;
        list->Next(prev) = list->Next(node);
    }
}

// Takes the first node out; 0 if the list is empty.
void* SList__PopFront(void* self) {
    SList* list = (SList*)self;
    char* node = list->head;
    if (!node) return 0;
    SList__Remove(list, node);
    return node;
}

void SList__PushFront(void* self, void* item) {
    SList* list = (SList*)self;
    char* node = (char*)item;
    list->Next(node) = list->head;
    list->head = node;
    if (!list->tail) list->tail = node;
}
}

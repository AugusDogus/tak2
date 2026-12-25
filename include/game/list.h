#ifndef GAME_LIST_H
#define GAME_LIST_H
#include "port/types.h"
#include "game/check.h"

// Doubly linked list of nodes that have members `prev` and `next`, at any offset (descriptive name).
// If it owns its nodes, Delete and the destructor delete them. T must be a complete type where a method is used.
template <class T> struct List {
    GP(T) head;
    GP(T) tail;
    S32 owns;
    S32 count;

    List(int own = 1)
    {
        tail = 0;
        head = 0;
        owns = own;
        count = 0;
    }
    ~List() { if (owns) DeleteAll(); }

    // Walks the list: Next(0) is the first node.
    T* Next(T* n) const
    {
        if (n) return n->next;
        return head;
    }
    void AddHead(T* n)
    {
        if (!head) {
            tail = n;
            head = n;
            n->next = 0;
            n->prev = 0;
        } else {
            n->next = head;
            n->prev = 0;
            head->prev = n;
            head = n;
        }
        count++;
    }
    void AddTail(T* n)
    {
        if (!head) {
            tail = n;
            head = n;
            n->next = 0;
            n->prev = 0;
        } else {
            n->next = 0;
            n->prev = tail;
            tail->next = n;
            tail = n;
        }
        count++;
    }
    void InsertBefore(T* n, T* at)
    {
        if (at->prev) at->prev->next = n;
        else head = n;
        n->prev = at->prev;
        n->next = at;
        at->prev = n;
        count++;
    }
    // Takes a node out without deleting it.
    void Remove(T* n)
    {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        n->prev = 0;
        n->next = 0;
        count--;
    }
    // Takes a node out and deletes it if the list owns its nodes.
    void Delete(T* n)
    {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        if (owns) {
            delete n;
        } else {
            n->prev = 0;
            n->next = 0;
        }
        count--;
    }
    void DeleteAll() { while (head) Delete(head); }
};

// Doubly linked list of nodes whose link words are at the byte offsets nextOff and prevOff.
// The functions that work on it are IntrusiveList__Init (set up), IntrusiveList__LinkArray (link an array) and IntrusiveList__*.
struct IntrusiveList {
    GP(char) head;
    GP(char) tail;
    S32 nextOff;
    S32 prevOff;
    GP(char)& Next(char* n) { return *(GP(char)*)(n + nextOff); }
    GP(char)& Prev(char* n) { return *(GP(char)*)(n + prevOff); }
};
typedef IntrusiveList IList;
SIZE_CHECK(IntrusiveList, 0x10);

// Singly linked list of nodes whose link word is at the byte offset nextOff.
// The functions that work on it are SList__Init (set up) and SList__*.
struct SList {
    GP(char) head;
    S32 nextOff;
    GP(char) tail;
    GP(char)& Next(char* n) { return *(GP(char)*)(n + nextOff); }
};
SIZE_CHECK(SList, 0xC);

// Task with its own stack (the name comes from the functions Task__*). Tasks are kept in three List<Task>: active, free, ended.
struct Task {
    GP(void) buf;          // stack
    GP(Task) prev;
    GP(Task) next;
    GFN(void, onExit, (Task*));   // 0x0C
    S32 id;                // 0x10, compared under a mask by Task__KillMatching
    S32 priority;          // 0x14, the active list is sorted by it, highest first
    S32 v;                 // 0x18, steps left to sleep
    char unk_1C[0x8];
    U32 w;                 // 0x24, top two bits: 1 sleeps for seconds (f), 2 for steps (v)
    F32 f;                 // 0x28, seconds left to sleep
    char ctx[1];           // 0x2C, saved registers
};
typedef Task CurNode;
OFFSET_CHECK(Task, w, 0x24);
OFFSET_CHECK(Task, ctx, 0x2C);

// The list of actors, ActorList, is in game/actor.h.
#endif

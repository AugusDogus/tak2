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
// The functions IntrusiveList__* also take lists with typed pointers in place of head and tail, and nodes of any type.
struct IntrusiveList {
    GP(char) head;
    GP(char) tail;
    S32 nextOff;
    S32 prevOff;
    GP(char)& Next(char* n) { return *(GP(char)*)(n + nextOff); }
    GP(char)& Prev(char* n) { return *(GP(char)*)(n + prevOff); }
};
SIZE_CHECK(IntrusiveList, 0x10);

// Singly linked list of nodes whose link word is at the byte offset nextOff.
// The functions SList__* also take lists with typed pointers in place of head and tail, and nodes of any type.
struct SList {
    GP(char) head;
    S32 nextOff;
    GP(char) tail;
    GP(char)& Next(char* n) { return *(GP(char)*)(n + nextOff); }
};
SIZE_CHECK(SList, 0xC);

// Saved state of a task that is not running. The registers themselves are on its stack.
struct TaskContext {
    GP(char) stackTop;
    GP(S32) frame;                  // 0x04, stack pointer; Task__SwitchContext restores the registers from here
};
SIZE_CHECK(TaskContext, 0x8);

// Bits of Task::flags
enum TaskFlags {
    kTaskRunsPaused = 1,            // also updated while the game is paused
    kTaskRealTime = 2,              // sleeps in real seconds, not in game time
    kTaskProtected = 4,             // Task__Kill leaves it alone
    kTaskSleepMask = 0xC0000000,
    kTaskSleepsSeconds = 0x40000000,
    kTaskSleepsSteps = 0x80000000
};

// Task with its own stack (the name comes from the functions Task__*). Tasks are kept in three List<Task>: active, free, ended.
struct Task {
    GP(void) buf;                   // the stack, stackSize + extraSize bytes; the arguments of the task are at its start
    GP(Task) prev;
    GP(Task) next;
    GFN(void, onExit, (Task*));     // 0x0C
    S32 id;                         // 0x10, compared under a mask by Task__KillMatching
    S32 priority;                   // 0x14, the active list is sorted by it, highest first
    S32 stepsLeft;                  // 0x18, updates to sleep
    S32 stackSize;                  // 0x1C
    S32 extraSize;                  // 0x20
    U32 flags;                      // 0x24, TaskFlags
    F32 secondsLeft;                // 0x28, seconds to sleep
    TaskContext context;            // 0x2C
};
SIZE_CHECK(Task, 0x34);
OFFSET_CHECK(Task, flags, 0x24);
OFFSET_CHECK(Task, context, 0x2C);

#ifndef TAK2_HOST
extern "C" {
extern List<Task> lbl_803D40C4;     // the active tasks
extern List<Task> lbl_803D40D4;     // the free tasks
extern List<Task> lbl_803D40E4;     // the tasks that ended in this update; their stacks are still to be freed
extern GP(Task) lbl_80405F20;       // the running task, 0 outside of tasks
}
#endif

// The list of actors, ActorList, is in game/actor.h.
#endif

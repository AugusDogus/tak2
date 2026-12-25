// Ending tasks from outside: one task, or all whose id matches a mask.
#define OWNS_801BC4C0
#include "game/functions.h"
#include "game/list.h"

// Bits of Task::w
enum TaskFlags {
    kTaskProtected = 4              // Task__Kill leaves it alone
};

extern "C" {
extern List<Task> lbl_803D40C4;     // the active tasks
extern List<Task> lbl_803D40D4;     // the free tasks
extern GP(Task) lbl_80405F20;       // the running task

// The running task cannot be killed: it ends with Task__Exit.
void Task__Kill(Task* task) {
    if (!task || task == lbl_80405F20 || (task->w & kTaskProtected)) return;
    if (task->onExit) task->onExit(task);
    MemFree(task->buf);
    task->buf = 0;
    lbl_803D40C4.Remove(task);
    lbl_803D40D4.AddHead(task);
}

// Kills every task but the running one whose id equals `id` in the bits of `mask`.
void Task__KillMatching(int id, int mask) {
    Task* task = lbl_803D40C4.head;
    int wanted = id & mask;
    while (task) {
        if (task == lbl_80405F20 || wanted != (task->id & mask)) {
            task = task->next;
        } else {
            Task* match = task;
            task = task->next;
            Task__Kill(match);
        }
    }
}
}

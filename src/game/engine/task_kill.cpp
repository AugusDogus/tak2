// Ending tasks from outside: one task, or all whose id matches a mask.
#include "game/functions.h"
#include "game/list.h"
#include "game/tasks.h"

extern "C" {
// The running task cannot be killed: it ends with Task__Exit.
void Task__Kill(Task* task) {
    if (!task || task == gCurrentTask || (task->flags & kTaskProtected)) return;
    if (task->onExit) task->onExit(task);
    MemFree(task->buf);
    task->buf = 0;
    gActiveTasks.Remove(task);
    gFreeTasks.AddHead(task);
}

// Kills every task but the running one whose id equals `id` in the bits of `mask`.
void Task__KillMatching(int id, int mask) {
    Task* task = gActiveTasks.head;
    int wanted = id & mask;
    while (task) {
        if (task == gCurrentTask || wanted != (task->id & mask)) {
            task = task->next;
        } else {
            Task* match = task;
            task = task->next;
            Task__Kill(match);
        }
    }
}
}

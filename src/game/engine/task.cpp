// Tasks: functions that run on a stack of their own and give up the processor by sleeping. Creation, sleeping and the
// update that resumes them each frame.
#define OWNS_801B9F00
#include "game/functions.h"
#include "game/heap.h"
#include "game/list.h"
#include "game/offset.h"

// Bits of Task::w.
enum TaskFlags {
    kTaskRunsPaused = 1,            // also updated while the game is paused
    kTaskRealTime = 2,              // sleeps in real seconds, not in game time
    kTaskCannotBeKilled = 4,        // Task__Kill ignores it
    kTaskSleepMask = 0xC0000000,
    kTaskSleepsSeconds = 0x40000000,
    kTaskSleepsSteps = 0x80000000
};

enum { kTaskSize = 0x34 };          // sizeof(Task) is too small: ctx has 8 bytes

extern "C" {
extern List<Task> lbl_803D40C4;     // active tasks, highest priority first
extern List<Task> lbl_803D40D4;     // free tasks
extern List<Task> lbl_803D40E4;     // tasks that ended in this update; their stacks are still to be freed
extern GP(Task) lbl_80405648;       // memory of all tasks
extern GP(Task) lbl_80405F20;       // the running task, 0 outside of tasks
extern char lbl_80405F38[12] __attribute__((section(".sbss")));     // saved context of the main program
void* MemAlloc(int size, int align);
int MemFree(void* memory);
void* memset(void*, int, unsigned);
// Second half of the context switch Task__SwitchContext: loads a context without saving the present one.
void LoadContext(void* to) asm("Task__SwitchContext+168");

int Task__InitializePool(int count) {
    Task* task = (Task*)MemAlloc(count * kTaskSize, 8);
    lbl_80405648 = task;
    for (int i = 0; i < count; i++) {
        lbl_803D40D4.AddHead(task);
        task = (Task*)((char*)task + kTaskSize);
    }
    lbl_80405F20 = 0;
    return 0;
}

// Ends all tasks at once, without their exit callbacks.
void Task__KillAll() {
    while (lbl_803D40C4.head) {
        Task* task = lbl_803D40C4.head;
        MemFree(task->buf);
        task->buf = 0;
        lbl_803D40C4.Remove(task);
        lbl_803D40D4.AddHead(task);
    }
    while (lbl_803D40E4.head) {
        Task* task = lbl_803D40E4.head;
        MemFree(task->buf);
        task->buf = 0;
        lbl_803D40E4.Remove(task);
        lbl_803D40D4.AddHead(task);
    }
    lbl_80405F20 = 0;
}

void Task__ShutdownPool() {
    Task__KillAll();
    List<Task>* free = &lbl_803D40D4;
    while (free->head) {
        Task* task = free->head;
        free->Remove(task);
    }
    if (lbl_80405648) {
        MemFree(lbl_80405648);
        lbl_80405648 = 0;
    }
}

// Keeps the list sorted: puts a task behind those of a higher priority and in front of those of the same one.
static inline void InsertByPriority(List<Task>& list, Task* task) {
    if (!list.head) {
        list.AddTail(task);
        return;
    }
    Task* at = list.head;
    while (at && at->priority > task->priority) at = at->next;
    if (!at) list.AddTail(task);
    else list.InsertBefore(task, at);
}

// Starts a task that runs `entry`; 0 if there is no free one. Its stack is cleared, and the caller may leave
// arguments for the task at the start of Task::buf. `flags`: TaskFlags.
Task* Task__Create(int entry, void (*onExit)(Task*), int id, int priority, int stackSize, int extraSize, U32 flags) {
    Task* task = lbl_803D40D4.head;
    if (!task) return 0;
    int size = stackSize + extraSize;
    task->priority = priority;
    OFF(S32, task, 0x1C) = stackSize;
    task->id = id;
    task->v = 0;
    task->f = 0.0f;
    OFF(S32, task, 0x20) = extraSize;
    task->onExit = onExit;
    task->w = flags;
    task->buf = MemAlloc(size, 8);
    memset(task->buf, 0, size);
    TaskContext__Init(task->ctx, entry, (char*)task->buf, stackSize, extraSize);
    lbl_803D40D4.Remove(task);
    InsertByPriority(lbl_803D40C4, task);
    return task;
}

// The running task sleeps for a number of updates; 0 and 1 both mean until the next one.
void Task__SleepSteps(int steps) {
    Task* task = lbl_80405F20;
    task->v = steps;
    task->w = (task->w & ~kTaskSleepMask) | kTaskSleepsSteps;
    TaskContext__Switch(lbl_80405F38, task->ctx);
}

// The running task sleeps for a time in seconds.
void Task__SleepSeconds(float seconds) {
    Task* task = lbl_80405F20;
    task->f = seconds;
    task->w = (task->w & ~kTaskSleepMask) | kTaskSleepsSeconds;
    TaskContext__Switch(lbl_80405F38, task->ctx);
}

// Ends the running task and does not return. Its stack is still in use here, so Task__UpdateAll frees it.
void Task__Exit() {
    Task* task = lbl_80405F20;
    if (task->onExit) task->onExit(task);
    lbl_803D40C4.Remove(task);
    lbl_803D40E4.AddHead(task);
    LoadContext(lbl_80405F38);
}

static inline int IsSet(int flag) {
    int set = 1;
    if (!flag) set = 0;
    return set;
}
static inline int StopsWhenPaused(Task* task) { return (task->w & kTaskRunsPaused) == 0; }

// Runs every task whose sleep is over until it sleeps again or ends, then recycles the ended ones.
// Times in seconds: realTime since the last update, and gameTime.
void Task__UpdateAll(int paused, float realTime, float gameTime) {
    lbl_80405F20 = lbl_803D40C4.head;
    while (lbl_80405F20) {
        Task* next = lbl_80405F20->next;
        if (IsSet(paused) & StopsWhenPaused(lbl_80405F20)) {
            lbl_80405F20 = next;
            continue;
        }
        if ((int)lbl_80405F20->w < 0) {     // kTaskSleepsSteps
            if (--lbl_80405F20->v <= 0) {
                lbl_80405F20->v = 0;
                TaskContext__Switch(lbl_80405F20->ctx, lbl_80405F38);
            }
        } else {
            if (lbl_80405F20->w & kTaskRealTime) lbl_80405F20->f -= realTime;
            else lbl_80405F20->f -= gameTime;
            if (lbl_80405F20->f <= 0.0f) {
                lbl_80405F20->f = 0.0f;
                TaskContext__Switch(lbl_80405F20->ctx, lbl_80405F38);
            }
        }
        lbl_80405F20 = next;
    }
    while (lbl_803D40E4.head) {
        lbl_80405F20 = lbl_803D40E4.head;
        MemFree(lbl_80405F20->buf);
        lbl_80405F20->buf = 0;
        lbl_803D40E4.Remove(lbl_80405F20);
        lbl_803D40D4.AddHead(lbl_80405F20);
    }
    lbl_80405F20 = 0;
}
}

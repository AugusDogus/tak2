// Tasks: functions that run on a stack of their own and give up the processor by sleeping. Creation, sleeping and the
// update that resumes them each frame.
#include "game/functions.h"
#include "game/heap.h"
#include "game/list.h"

extern "C" {
extern GP(Task) lbl_80405648;       // memory of all tasks
extern TaskContext lbl_80405F38[1] __attribute__((section(".sbss")));     // saved context of the main program
// Second half of the context switch Task__SwitchContext: loads a context without saving the present one.
void ResumeContext(TaskContext* to) asm("Task__SwitchContext+168");

int Task__InitializePool(int count) {
    Task* task = (Task*)MemAlloc(count * sizeof(Task), 8);
    lbl_80405648 = task;
    for (int i = 0; i < count; i++) {
        lbl_803D40D4.AddHead(task);
        task++;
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
Task* Task__Create(void (*entry)(), void (*onExit)(Task*), int id, int priority, int stackSize, int extraSize, U32 flags) {
    Task* task = lbl_803D40D4.head;
    if (!task) return 0;
    int size = stackSize + extraSize;
    task->priority = priority;
    task->stackSize = stackSize;
    task->id = id;
    task->stepsLeft = 0;
    task->secondsLeft = 0.0f;
    task->extraSize = extraSize;
    task->onExit = onExit;
    task->flags = flags;
    task->buf = MemAlloc(size, 8);
    memset(task->buf, 0, size);
    TaskContext__Init(&task->context, entry, (char*)task->buf, stackSize, extraSize);
    lbl_803D40D4.Remove(task);
    InsertByPriority(lbl_803D40C4, task);
    return task;
}

// The running task sleeps for a number of updates; 0 and 1 both mean until the next one.
void Task__SleepSteps(int steps) {
    Task* task = lbl_80405F20;
    task->stepsLeft = steps;
    task->flags = (task->flags & ~kTaskSleepMask) | kTaskSleepsSteps;
    TaskContext__Switch(lbl_80405F38, &task->context);
}

// The running task sleeps for a time in seconds.
void Task__SleepSeconds(float seconds) {
    Task* task = lbl_80405F20;
    task->secondsLeft = seconds;
    task->flags = (task->flags & ~kTaskSleepMask) | kTaskSleepsSeconds;
    TaskContext__Switch(lbl_80405F38, &task->context);
}

// Ends the running task and does not return. Its stack is still in use here, so Task__UpdateAll frees it.
void Task__Exit() {
    Task* task = lbl_80405F20;
    if (task->onExit) task->onExit(task);
    lbl_803D40C4.Remove(task);
    lbl_803D40E4.AddHead(task);
    ResumeContext(lbl_80405F38);
}

static inline int IsSet(int flag) {
    int set = 1;
    if (!flag) set = 0;
    return set;
}
static inline int StopsWhenPaused(Task* task) { return (task->flags & kTaskRunsPaused) == 0; }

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
        if ((int)lbl_80405F20->flags < 0) {     // kTaskSleepsSteps
            if (--lbl_80405F20->stepsLeft <= 0) {
                lbl_80405F20->stepsLeft = 0;
                TaskContext__Switch(&lbl_80405F20->context, lbl_80405F38);
            }
        } else {
            if (lbl_80405F20->flags & kTaskRealTime) lbl_80405F20->secondsLeft -= realTime;
            else lbl_80405F20->secondsLeft -= gameTime;
            if (lbl_80405F20->secondsLeft <= 0.0f) {
                lbl_80405F20->secondsLeft = 0.0f;
                TaskContext__Switch(&lbl_80405F20->context, lbl_80405F38);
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

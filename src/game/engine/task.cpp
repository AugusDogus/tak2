// Tasks: functions that run on a stack of their own and give up the processor by sleeping. Creation, sleeping and the
// update that resumes them each frame.
#include "game/functions.h"
#include "game/heap.h"
#include "game/list.h"
#include "game/tasks.h"

Task* gTaskPool = 0;                // memory of all tasks
TaskContext gMainContext;           // saved context of the main program
static S32 sUnused8;                // nothing uses it

List<Task> gActiveTasks(0);         // the active tasks
List<Task> gFreeTasks(0);           // the free tasks
List<Task> gEndedTasks(0);          // the tasks that ended in this update; their stacks are still to be freed

extern "C" {
// Second half of the context switch Task__SwitchContext: loads a context without saving the present one.
void ResumeContext(TaskContext* to) asm("Task__SwitchContext+168");

int Task__InitializePool(int count) {
    Task* task = (Task*)MemAlloc(count * sizeof(Task), 8);
    gTaskPool = task;
    for (int i = 0; i < count; i++) {
        gFreeTasks.AddHead(task);
        task++;
    }
    gCurrentTask = 0;
    return 0;
}

// Ends all tasks at once, without their exit callbacks.
void Task__KillAll() {
    while (gActiveTasks.head) {
        Task* task = gActiveTasks.head;
        MemFree(task->buf);
        task->buf = 0;
        gActiveTasks.Remove(task);
        gFreeTasks.AddHead(task);
    }
    while (gEndedTasks.head) {
        Task* task = gEndedTasks.head;
        MemFree(task->buf);
        task->buf = 0;
        gEndedTasks.Remove(task);
        gFreeTasks.AddHead(task);
    }
    gCurrentTask = 0;
}

void Task__ShutdownPool() {
    Task__KillAll();
    List<Task>* free = &gFreeTasks;
    while (free->head) {
        Task* task = free->head;
        free->Remove(task);
    }
    if (gTaskPool) {
        MemFree(gTaskPool);
        gTaskPool = 0;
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
    Task* task = gFreeTasks.head;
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
    gFreeTasks.Remove(task);
    InsertByPriority(gActiveTasks, task);
    return task;
}

// The running task sleeps for a number of updates; 0 and 1 both mean until the next one.
void Task__SleepSteps(int steps) {
    Task* task = gCurrentTask;
    task->stepsLeft = steps;
    task->flags = (task->flags & ~kTaskSleepMask) | kTaskSleepsSteps;
    TaskContext__Switch(&gMainContext, &task->context);
}

// The running task sleeps for a time in seconds.
void Task__SleepSeconds(float seconds) {
    Task* task = gCurrentTask;
    task->secondsLeft = seconds;
    task->flags = (task->flags & ~kTaskSleepMask) | kTaskSleepsSeconds;
    TaskContext__Switch(&gMainContext, &task->context);
}

// Ends the running task and does not return. Its stack is still in use here, so Task__UpdateAll frees it.
void Task__Exit() {
    Task* task = gCurrentTask;
    if (task->onExit) task->onExit(task);
    gActiveTasks.Remove(task);
    gEndedTasks.AddHead(task);
    ResumeContext(&gMainContext);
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
    gCurrentTask = gActiveTasks.head;
    while (gCurrentTask) {
        Task* next = gCurrentTask->next;
        if (IsSet(paused) & StopsWhenPaused(gCurrentTask)) {
            gCurrentTask = next;
            continue;
        }
        if ((int)gCurrentTask->flags < 0) {     // kTaskSleepsSteps
            if (--gCurrentTask->stepsLeft <= 0) {
                gCurrentTask->stepsLeft = 0;
                TaskContext__Switch(&gCurrentTask->context, &gMainContext);
            }
        } else {
            if (gCurrentTask->flags & kTaskRealTime) gCurrentTask->secondsLeft -= realTime;
            else gCurrentTask->secondsLeft -= gameTime;
            if (gCurrentTask->secondsLeft <= 0.0f) {
                gCurrentTask->secondsLeft = 0.0f;
                TaskContext__Switch(&gCurrentTask->context, &gMainContext);
            }
        }
        gCurrentTask = next;
    }
    while (gEndedTasks.head) {
        gCurrentTask = gEndedTasks.head;
        MemFree(gCurrentTask->buf);
        gCurrentTask->buf = 0;
        gEndedTasks.Remove(gCurrentTask);
        gFreeTasks.AddHead(gCurrentTask);
    }
    gCurrentTask = 0;
}
}

#ifndef GAME_TASKS_H
#define GAME_TASKS_H
// The running task and the lists of the tasks. Not in game/list.h: the order in which the file runtime sees the declarations
// is the order of its variables.
#include "game/list.h"

#ifndef TAK2_HOST
extern "C" {
extern GP(Task) gCurrentTask;       // the running task, 0 outside of tasks
extern List<Task> gActiveTasks;
extern List<Task> gFreeTasks;
extern List<Task> gEndedTasks;      // ended in this update; their stacks are still to be freed
}
#endif
#endif

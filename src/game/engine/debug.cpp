// Platform start hook, report of missing files, the stack switch of the tasks, and the debug message buffer.
#define OWNS_801B76F4
#include "game/functions.h"
#include "newlib/stdarg.h"

// Saved state of a task that is not running (Task::ctx). The registers themselves are on its stack.
struct TaskContext {
    GP(char) stackTop;
    GP(S32) frame;                  // 0x04, stack pointer; Task__SwitchContext restores the registers from here
};

// Words of the frame that Task__SwitchContext restores
enum {
    kFrameSize = 0xE8,
    kFrameReturnAddress = 1,
    kFrameConditionRegister = 2
};

enum { kMessageBufferWords = 0x140 };

extern "C" {
extern GP(const char) lbl_80405F1C;                 // argument of the last Debug__ReportMissingFile
extern S32 lbl_803D4174[kMessageBufferWords];       // message buffer
extern U8 lbl_80405F24;                             // first argument of Debug__InitializeMessageBuffer
extern char gDebugStream[];                         // text of the last DebugPrintf
void fn_801B7714();
int fn_801B7740(const char* name);
char* __builtin_saveregs();                         // with this type va_start copies in place, without a call of memcpy

void fn_801B76F4() { fn_801B7714(); }

void fn_801B7714() {}

// Called with the name of a file that could not be opened. Callers pass 1 as a second argument.
void Debug__ReportMissingFile(const char* name) { fn_801B7740(lbl_80405F1C = name); }

int fn_801B7740(const char*) { return 1; }

// Prepares a new task: the first switch to it "returns" to the entry function on the new stack.
void TaskContext__Init(TaskContext* context, int entry, char* stack, int stackSize, int extraSize) {
    int topOffset = ((extraSize + stackSize) & ~7) - 0x10;
    char* top = stack + topOffset;
    S32* frame = (S32*)(top - kFrameSize);
    context->stackTop = top;
    context->frame = frame;
    volatile int conditionRegister;
    asm volatile ("mfcr %0" : "=r" (conditionRegister));
    frame[kFrameReturnAddress] = entry;
    frame[kFrameConditionRegister] = conditionRegister;
}

// Switches stacks: saves the running code in `from` and goes on with `to`.
void TaskContext__Switch(TaskContext* to, TaskContext* from) { Task__SwitchContext((int)to, (int)from); }

// Fills the buffer with ones or zeros.
void Debug__InitializeMessageBuffer(U8 value, int fillWithOnes) {
    int fill = 0;
    if (fillWithOnes) fill = -1;
    S32* p = lbl_803D4174;
    for (int i = 0; i < kMessageBufferWords; i++) *p++ = fill;
    lbl_80405F24 = value;
}

// The text is formatted but not printed anywhere.
void DebugPrintf(const char* format, ...) {
    va_list args;
    va_start(args, format);
    vsprintf(gDebugStream, format, args);
}
}

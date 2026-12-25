// Platform start hook, report of missing files, the stack switch of the tasks, and the debug message buffer.
#include "game/functions.h"
#include "game/list.h"
#include "newlib/stdarg.h"

// The frame that Task__SwitchContext restores: its size in bytes and the numbers of two of its words
enum {
    kFrameSize = 0xE8,
    kFrameReturnAddress = 1,
    kFrameConditionRegister = 2
};

enum { kMessageBufferWords = 0x140 };

static char sUnusedText[0x80];                      // nothing uses it

const char* gMissingFileName;                       // argument of the last Debug__ReportMissingFile
Task* gCurrentTask;                                 // the running task, 0 outside of tasks
S32 gDebugMessageBuffer[kMessageBufferWords];       // message buffer
U8 gDebugMessageValue;                               // first argument of Debug__InitializeMessageBuffer
char gDebugStream[0x200];                           // text of the last DebugPrintf

extern "C" {
char* __builtin_saveregs();                         // with this type va_start copies in place, without a call of memcpy

void Platform__Startup() { Platform__StartupHook(); }

void Platform__StartupHook() {}

// Called with the name of a file that could not be opened. The second argument is not used.
void Debug__ReportMissingFile(const char* name, int) { Debug__OnMissingFile(gMissingFileName = name); }

int Debug__OnMissingFile(const char*) { return 1; }

// Prepares a new task: the first switch to it "returns" to the entry function on the new stack.
void TaskContext__Init(TaskContext* context, void (*entry)(), char* stack, int stackSize, int extraSize) {
    int topOffset = ((extraSize + stackSize) & ~7) - 0x10;
    char* top = stack + topOffset;
    S32* frame = (S32*)(top - kFrameSize);
    context->stackTop = top;
    context->frame = frame;
    volatile int conditionRegister;
    asm volatile ("mfcr %0" : "=r" (conditionRegister));
    frame[kFrameReturnAddress] = (S32)entry;
    frame[kFrameConditionRegister] = conditionRegister;
}

// Switches stacks: saves the running code in `from` and goes on with `to`.
void TaskContext__Switch(TaskContext* to, TaskContext* from) { Task__SwitchContext(to, from); }

// Fills the buffer with ones or zeros.
void Debug__InitializeMessageBuffer(U8 value, int fillWithOnes) {
    int fill = 0;
    if (fillWithOnes) fill = -1;
    S32* p = gDebugMessageBuffer;
    for (int i = 0; i < kMessageBufferWords; i++) *p++ = fill;
    gDebugMessageValue = value;
}

// The text is formatted but not printed anywhere.
void DebugPrintf(const char* format, ...) {
    va_list args;
    va_start(args, format);
    vsprintf(gDebugStream, format, args);
}
}

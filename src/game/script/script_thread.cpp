// The threads of the "ts" animation scripts: loading a script, making and freeing a thread, starting an entry, running it,
// and the size of its save data. First the source of the ids of actors and database objects.
#include "game/functions.h"
#include "game/script.h"
#include "game/events.h"
#include "game/simple.h"
#include "game/variables.h"

extern "C" {
ts_NativeTable gNativeTable;
ts_OpcodeFn kOpcodeHandlers[140] = {
    AnimScript__OpStartAnimation, AnimScript__OpStopAnimation, AnimScript__OpPop, AnimScript__OpStartAnimationBlended, AnimScript__OpWaitFrames,
    AnimScript__OpEnd, AnimScript__OpDrop3, AnimScript__OpDropVector, AnimScript__OpJump, AnimScript__OpGotoEntry, AnimScript__OpNop,
    AnimScript__OpJumpIfTrue, AnimScript__OpJumpIfFalse, AnimScript__OpJumpIfFalse2, AnimScript__OpSetLabel, AnimScript__OpWaitOnGround,
    AnimScript__OpNop2, AnimScript__OpTestAnimFinished, AnimScript__OpWaitAnimFrame, AnimScript__OpWaitAnimFinished, AnimScript__OpSetActorFlags,
    AnimScript__OpClearActorFlags, AnimScript__Op22Unused, AnimScript__Op23Unused, AnimScript__Op24Unused, AnimScript__Op25Unused,
    AnimScript__Op26Unused, AnimScript__Op27Unused, AnimScript__Op28Unused, AnimScript__Op29Unused, AnimScript__Op30Unused, AnimScript__Op31Unused,
    AnimScript__Op32Unused, AnimScript__Op33Unused, AnimScript__Op34Unused, AnimScript__Op35Unused, (ts_OpcodeFn)AnimScript__OpNop36,
    (ts_OpcodeFn)AnimScript__Op37Unused, (ts_OpcodeFn)AnimScript__Op38Unused, (ts_OpcodeFn)AnimScript__Op39Unused, AnimScript__OpWaitBlendFinished,
    AnimScript__Op41Unused, AnimScript__Op42Unused, AnimScript__Op43Unused, AnimScript__Op44Unused, AnimScript__OpPauseAnimation,
    AnimScript__OpResumeAnimation, (ts_OpcodeFn)AnimScript__Op47Unused, AnimScript__OpJumpIfLessEqual, AnimScript__OpJumpIfLess,
    AnimScript__OpJumpIfNotEqual, AnimScript__OpJumpIfGreaterEqual, AnimScript__OpJumpIfGreater, AnimScript__OpRandomInt, AnimScript__OpGetAnimFrame,
    AnimScript__OpLoadLabel, AnimScript__OpCompare, AnimScript__OpTestActorFlags, AnimScript__OpTestLabelGroup, AnimScript__OpTestAnimFinished2,
    AnimScript__OpRandomChance, AnimScript__OpTestAnimFrameReached, AnimScript__OpTestBlendFinished, AnimScript__OpSwitch, AnimScript__Op64Unused,
    AnimScript__OpResumeSecondaryAnimation, AnimScript__Op66Unused, AnimScript__Op67Unused, AnimScript__OpTestOnGround, AnimScript__OpPushInt,
    AnimScript__OpPushFloat, AnimScript__OpDrop, AnimScript__OpSwap, AnimScript__OpPick, AnimScript__OpPushVariable, AnimScript__OpPopVariable,
    AnimScript__OpAdd, AnimScript__OpSubtract, AnimScript__OpMultiply, AnimScript__OpDivide, AnimScript__OpModulo, AnimScript__OpBitAnd,
    AnimScript__OpBitOr, AnimScript__OpBitXor, AnimScript__OpBitNot, AnimScript__OpLogicalAnd, AnimScript__OpLogicalOr, AnimScript__OpLogicalNot,
    AnimScript__OpToInt, AnimScript__OpToFloat, AnimScript__OpCompareStack, AnimScript__OpJumpIfStackNotEqual, AnimScript__OpJumpIfStackEqual,
    AnimScript__OpJumpIfStackLess, AnimScript__OpJumpIfStackGreater, AnimScript__OpJumpIfStackLessEqual, AnimScript__OpJumpIfStackGreaterEqual,
    AnimScript__OpCallNative, AnimScript__OpCall, AnimScript__OpReturn, AnimScript__OpPushString, AnimScript__OpWaitSeconds,
    AnimScript__OpStartAnimationMasked, AnimScript__OpStopAnimationOnChannel, AnimScript__OpTestAnimFinishedOnChannel,
    AnimScript__OpTestAnimFrameOnChannel, AnimScript__OpWaitAnimFinishedOnChannel, AnimScript__OpWaitAnimFrameOnChannel,
    AnimScript__OpBlendAnimationMasked, AnimScript__OpWaitBlendOnChannel, AnimScript__OpPauseAnimationOnChannel,
    AnimScript__OpResumeAnimationOnChannel, AnimScript__OpGetAnimFrameOnChannel, AnimScript__OpMin, AnimScript__OpMax, AnimScript__OpAbs,
    AnimScript__OpCallIfNotEqual, AnimScript__OpCallIfEqual, AnimScript__OpCallIfLess, AnimScript__OpCallIfGreater, AnimScript__OpCallIfLessEqual,
    AnimScript__OpCallIfGreaterEqual, AnimScript__OpPushCondition, AnimScript__OpPopCondition, AnimScript__OpLoadIndirectInt,
    AnimScript__OpLoadIndirectInt2, AnimScript__OpLoadIndirectFloat, AnimScript__OpDropReturn, AnimScript__OpPushReturn, Script__SaveVariableToStack,
    Script__RestoreVariableFromStack, AnimScript__OpSetAnimRate, AnimScript__OpSetSecondaryAnimRate, AnimScript__OpSetLabelLow,
    AnimScript__OpPushLabelLow, AnimScript__OpSetLabelHigh, AnimScript__OpPushLabelHigh, (ts_OpcodeFn)AnimScript__OpNop137,
    (ts_OpcodeFn)AnimScript__OpNop138, (ts_OpcodeFn)AnimScript__OpNop139
};
ts_MemoryStats gScriptMemory = { 0, 0, 0, 0, 0, 0, 0 };
}
IdGenerator gScriptSystem;

static inline int Align4(int n) { return (n + 3) & ~3; }

IdGenerator::IdGenerator()
{
    first = 0x100;
    next = 0x100;
    enabled = 1;
    initialised = 0;
}

IdGenerator::~IdGenerator() {}

extern "C" void IdGenerator__SetNext(IdGenerator* self, int next) { self->next = next; }

extern "C" void ts_Init(IdGenerator* self)
{
    self->initialised = 1;
    self->next = self->first;
}

// Keeps the ids that are given out so far: from now on ts_Init goes back to the next one.
extern "C" void IdGenerator__Commit(IdGenerator* self)
{
    if (self->enabled) self->first = self->next;
}

extern "C" int IdGenerator__Allocate(IdGenerator* self)
{
    int id;
    if (self->enabled) id = self->next++;
    else id = 0x7fffffff;
    return id;
}

// The id of a database record of a thread's script file, 0 without a thread.
extern "C" int AnimScript__GetThreadSource(ts_Actor* ts, int thread)
{
    ts_Thread* t = ts->threads[thread];
    if (!t) return 0;
    return t->source;
}

// Finds a script, from its file if it is not in the database yet, and makes the thread if `create` is set.
extern "C" int AnimScript__LoadThread(ts_Actor* ts, int thread, const char* name, int type, int create)
{
    char* script = (char*)AnimScript__FindCode(name);
    if (script == 0) {
        void* file = (void*)dblLoad(name, 0, 0);
        if (file == 0) return 0;
        script = dblFindSection(type, "1000", (DatabaseFile*)file, 0);
        AnimScript__RegisterCode(script, name);
    }
    if (script != 0) {
        if (create == 0) return 1;
        int unused;
        AnimScript__CreateThread(ts, thread, (ts_Script*)script);
        ts->threads[thread]->source = Database__GetFirstRecordId(name, (U16*)&unused);
        if ((unsigned)thread <= TS_THREAD_ANIM3) ts->threads[thread]->flags |= TS_STARTED;
        return 1;
    }
    return 0;
}

// Makes a thread. Its arrays are one block, in the order natives, nativeArgs, vars, varTypes, stack, stackTypes, callStack;
// the part from vars on is its state in save data.
extern "C" void AnimScript__CreateThread(ts_Actor* ts, int thread, ts_Script* script)
{
    int total = 0;
    int size;
    int nativeArgs = 0;
    int vars = 0, varTypes = 0;
    int stack = 0, stackTypes = 0;
    int callStack = 0;
    ts_Thread* t = (ts_Thread*)MemAlloc(sizeof(ts_Thread), 8);
    memset(t, 0, sizeof(ts_Thread));
    t->script = script;
    t->magic = 0xbeeffeed;
    ts->threads[thread] = t;
    t->saved = 1;
    t->sp = -1;
    t->callSp = -1;
    t->preRestoreEntry = -1;
    t->postRestoreEntry = -1;
    // The sizes in the script are not used.
    t->script->stackSize = 16;
    t->script->callDepth = 6;
    gScriptMemory.threads++;
    if (t->script->importCount) {
        total = t->script->importCount * sizeof(S32);
        gScriptMemory.natives += total;
        nativeArgs = total;
        int argSize = t->script->importCount * sizeof(S32);
        gScriptMemory.nativeArgs += argSize;
        total += argSize;
    }
    if (t->script->varCount) {
        size = t->script->varCount * sizeof(F32);
        gScriptMemory.vars += size;
        vars = total;
        total += size;
        varTypes = total;
        size = Align4(t->script->varCount);
        gScriptMemory.vars += size;
        total += size;
    }
    if (t->script->stackSize) {
        size = t->script->stackSize * sizeof(F32);
        gScriptMemory.stacks += size;
        stack = total;
        total += size;
        stackTypes = total;
        size = Align4(t->script->stackSize);
        gScriptMemory.stacks += size;
        total += size;
    }
    if (t->script->callDepth) {
        size = t->script->callDepth * sizeof(S32);
        gScriptMemory.callStacks += size;
        callStack = total;
        total += size;
    }
    gScriptMemory.total += total;
    char* block = new char[total];
    memset(block, 0, total);
    t->stateSize = total - vars;
    t->state = block + vars;
    if (t->script->importCount) {
        t->natives = (S32*)block;
        t->nativeArgs = (S32*)(block + nativeArgs);
    } else {
        t->natives = 0;
        t->nativeArgs = 0;
    }
    if (t->script->varCount) {
        t->vars = (F32*)(block + vars);
        t->varTypes = (U8*)(block + varTypes);
        for (unsigned i = 0; i < t->script->varCount; i++) {
            if (t->script->vars[i].type) {
                t->vars[i] = t->script->vars[i].initial;
                t->varTypes[i] = t->script->vars[i].type;
            }
        }
    } else {
        t->vars = 0;
        t->varTypes = 0;
    }
    if (t->script->stackSize) {
        t->stack = (F32*)(block + stack);
        t->stackTypes = (U8*)(block + stackTypes);
    } else {
        t->stack = 0;
        t->stackTypes = 0;
    }
    if (t->script->callDepth) t->callStack = (S32*)(block + callStack);
    else t->callStack = 0;
    if (gNativeTable.count) {
        for (int i = 0; i < t->script->importCount; i++) {
            int nameHash = t->script->imports[i].nameHash;
            for (int j = 0; j < gNativeTable.count; j++) {
                if (nameHash == gNativeTable.entries[j].nameHash) {
                    t->natives[i] = gNativeTable.entries[j].fn;
                    t->nativeArgs[i] = gNativeTable.entries[j].arg;
                    break;
                }
            }
        }
    }
}

// Frees a thread and the strings of its variables.
extern "C" void AnimScript__DestroyThread(ts_Actor* ts, int thread)
{
    ts_Thread* t = ts->threads[thread];
    if (t->vars) {
        for (unsigned i = 0; i < t->script->varCount; i++) {
            if (t->varTypes[i] == TS_HEAP_STRING) MemFree(*(GP(char)*)&t->vars[i]);
        }
    }
    if (t) {
        // The arrays are one block, which starts with the first that exists.
        if (t->natives) {
            delete[] t->natives;
            t->natives = 0;
        } else if (t->vars) {
            delete[] t->vars;
            t->vars = 0;
        } else if (t->varTypes) {
            delete[] t->varTypes;
            t->varTypes = 0;
        } else if (t->stack) {
            delete[] t->stack;
            t->stack = 0;
        } else if (t->callStack) {
            delete[] t->callStack;
            t->callStack = 0;
        }
        MemFree(t);
    }
    ts->threads[thread] = 0;
}

// Starts a thread at a label (entry in the high byte, sub-action in the low one). Without `restart` nothing happens if it
// is in the same entry already.
extern "C" void ts_StartScript(ts_Actor* ts, int thread, unsigned label, int restart)
{
    if (!restart) {
        if ((ts->threads[thread]->label & 0xff00) == (label & 0xff00)) return;
    }
    if (ts->scriptFlags & TS_KEEP_SCRIPT) return;
    ts_Thread* t = ts->threads[thread];
    if (t) {
        t->callSp = -1;
        t->sp = -1;
    }
    AnimScript__SetLabelAddress(ts, thread, label >> 8);
    t->ticksLeft = 0;
    t->label = label;
}

// Sets the address from the table of entries at the start of the code.
extern "C" void AnimScript__SetLabelAddress(ts_Actor* ts, int thread, int entry)
{
    int code = ts->threads[thread] ? (int)ts->threads[thread]->script->code : 0;
    S32* entries = ts->threads[thread] ? ts->threads[thread]->script->code : 0;
    ts->threads[thread]->pc = (S32*)(code + entries[entry]);
    ts->threads[thread]->ticksLeft = 0;
}

// Runs a thread for some ticks: when its wait is over, opcodes are executed until one of them stops it.
extern "C" void ts_Advance(ts_Actor* ts, int thread, int ticks)
{
    if (!ticks) return;
    int paused = ts->threads[thread]->flags & TS_PAUSED;
    if (paused) return;
    if (!ts->threads[thread]->pc) return;
    ts->threads[thread]->ticksLeft = ts->threads[thread]->ticksLeft - ticks;
    if (ts->threads[thread]->ticksLeft > 0) return;
    Profiler__Start(PROFILE_SCRIPT_PROCESSING);
    ts->threads[thread]->ticksLeft = 0;
    if ((ts->threads[thread]->flags & (TS_TRACE | TS_TRACE2)) != 0) {
        const char* name = 0;
        CActor* actor = ts->actorInfo.actor;
        if (actor && IsType(actor, kClass_Simple)) name = ((CSimple*)actor)->name;
        if (!name) name = ts->Name();
        char text[200];
        sprintf(text, "Processing script %s: address 0x%08x", name, ts->threads[thread]->pc);
        CmdCon__PrintNotify(gConsole, text);
    }
    int stop;
    do {
        S32* pc = ts->threads[thread]->pc;
        int op = *pc;
        ts->threads[thread]->pc = pc + 1;
        stop = kOpcodeHandlers[op](ts, thread, &ts->threads[thread]->pc);
    } while (stop != 1);
    Profiler__Stop(PROFILE_SCRIPT_PROCESSING);
}

// Copies the values of the variables that both scripts declare.
extern "C" int AnimScript__CopyVariablesByName(ts_Actor* to, int toThread, ts_Actor* from, int fromThread)
{
    ts_Thread* d = to->threads[toThread];
    ts_Thread* s = from->threads[fromThread];
    for (unsigned i = 0; i < d->script->varCount; i++) {
        for (unsigned j = 0; j < s->script->varCount; j++) {
            if (s->script->vars[j].nameHash == d->script->vars[i].nameHash) {
                d->vars[i] = s->vars[j];
                break;
            }
        }
    }
}

static inline U32 AddString(U32 size, const char* s)
{
    size++;
    size += strlen(s);
    return size;
}

// Bytes of save data that a thread needs, a multiple of 16: the header, the state and the strings.
extern "C" int AnimScript__GetThreadSaveSize(ts_Actor* ts, int thread)
{
    ts_Thread* t = ts->threads[thread];
    unsigned strings = 0;
    if (!t || !t->saved) return 0;
    int size = t->stateSize + kSavedThreadHeader;
    if (t->vars) {
        for (unsigned i = 0; i < t->script->varCount; i++) {
            if (t->varTypes[i] == TS_HEAP_STRING) strings = AddString(strings, *(GP(char)*)&t->vars[i]);
        }
    }
    size += strings;
    t->stringSize = strings;
    return size + (((size ^ 0xf) + 1) & 0xf);
}

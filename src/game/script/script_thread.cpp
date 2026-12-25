// The threads of the "ts" animation scripts: loading a script, making and freeing a thread, starting an entry, running it,
// and the size of its save data. First the source of the ids of actors and database objects.
#define OWNS_802A080C
#include "game/functions.h"
#include "game/script.h"
#include "game/events.h"
#include "game/simple.h"
#include "game/variables.h"

extern "C" {
void AnimScript__CreateThread(ts_Actor* ts, int thread, ts_Script* script);
void AnimScript__SetLabelAddress(ts_Actor* ts, int thread, int entry);
}

enum { kSavedThreadHeader = 0x34 };  // bytes before the state of a thread in save data

static inline int Align4(int n) { return (n + 3) & ~3; }

// Constructor
extern "C" IdGenerator* IdGenerator__Construct(IdGenerator* self)
{
    self->first = 0x100;
    self->next = 0x100;
    self->enabled = 1;
    self->initialised = 0;
    return self;
}

// Destructor
extern "C" void IdGenerator__Destroy(IdGenerator* self, int flags) { if (flags & 1) operator delete(self); }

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

// The database object of a thread's script file.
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
        script = dblFindSection(type, "1000", file, 0);
        AnimScript__RegisterCode(script, name);
    }
    if (script != 0) {
        if (create == 0) return 1;
        int unused;
        AnimScript__CreateThread(ts, thread, (ts_Script*)script);
        ts->threads[thread]->source = Database__GetFirstRecordId((int)name, (int)&unused);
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
    lbl_803A92C4.threads++;
    if (t->script->importCount) {
        total = t->script->importCount * sizeof(S32);
        lbl_803A92C4.natives += total;
        nativeArgs = total;
        int argSize = t->script->importCount * sizeof(S32);
        lbl_803A92C4.nativeArgs += argSize;
        total += argSize;
    }
    if (t->script->varCount) {
        size = t->script->varCount * sizeof(F32);
        lbl_803A92C4.vars += size;
        vars = total;
        total += size;
        varTypes = total;
        size = Align4(t->script->varCount);
        lbl_803A92C4.vars += size;
        total += size;
    }
    if (t->script->stackSize) {
        size = t->script->stackSize * sizeof(F32);
        lbl_803A92C4.stacks += size;
        stack = total;
        total += size;
        stackTypes = total;
        size = Align4(t->script->stackSize);
        lbl_803A92C4.stacks += size;
        total += size;
    }
    if (t->script->callDepth) {
        size = t->script->callDepth * sizeof(S32);
        lbl_803A92C4.callStacks += size;
        callStack = total;
        total += size;
    }
    lbl_803A92C4.total += total;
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
    if (ts->scriptFlags & 0x20000000) return;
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
        stop = lbl_803A9094[op](ts, thread, &ts->threads[thread]->pc);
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

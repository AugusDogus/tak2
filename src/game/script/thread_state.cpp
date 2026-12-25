// Saving and restoring the script threads of an actor. Pointers in the variables are replaced by ids while the state is copied.
#define OWNS_802A5CE4
#include "game/functions.h"
#include "game/actor.h"
#include "game/actor_mgr.h"
#include "game/script.h"

// Header of one thread in save data. The state block and the heap strings follow, padded to 16 bytes.
struct SavedThread {
    S32 sp;
    S32 callSp;
    S32 pcOffset;           // 0x08, from the start of the code
    S32 stateSize;
    S32 stringSize;         // 0x10
    S32 nextOpcode;         // 0x14, written only
    S32 scriptFlags;
    S32 preRestoreEntry;    // 0x1C
    S32 postRestoreEntry;   // 0x20
    U16 label;
    U8 flags;
    S32 ticksLeft;          // 0x28
    S32 condition;
    S32 source;             // 0x30
    char state[1];          // 0x34
};
enum { kSavedThreadHeader = 0x34 };

extern "C" {
// Bytes up to the next multiple of 16.
static inline int AlignPadding(int size) { return ((size ^ 0xF) + 1) & 0xF; }

// Whether the pointer is an actor of the stage; it may be any value.
int Cast__ContainsActor(void* actor) {
    ActorListNode* n = (ActorListNode*)gActorMgr;   // one variable for both pointers, or the registers differ
    CActorMgr* mgr = (CActorMgr*)n;
    n = mgr->all.head;
    while (n) {
        if (n->actor == actor) return 1;
        n = mgr->all.Next(n);
    }
    return 0;
}

// Save value of an object of the level database, 0 when it is none.
int Database__GetObjectSaveValue(void* object) { return Database__GetLinkedValueForObject((char*)object); }

// The actor with a save key, 0 when there is none.
CActor* CActorMgr__FindBySaveKey(int saveKey) {
    for (ActorListNode* n = gActorMgr->all.Next(0); n; n = gActorMgr->all.Next(n)) {
        if (n->actor->saveKey == saveKey) return n->actor;
    }
    return 0;
}

// Whether the actor has any script thread.
int AnimScript__HasThreads(ts_Actor* ts) {
    int found = 0;
    for (int i = 0; i < TS_THREAD_COUNT; i++) {
        if (ts->threads[i]) found = 1;
    }
    return found;
}

// Marks a thread as part of the save data.
void AnimScript__SetThreadSaved(ts_Actor* ts, int thread, int saved) {
    ts_Thread* t = ts->threads[thread];
    if (t) t->saved = saved;
}

// Sets the test for actors that must not be saved by reference.
void AnimScript__SetSaveExclusionTest(int (*isExcluded)(CActor*)) { lbl_80405840 = isExcluded; }

// Replaces the object pointers among the variables by ids (toIds) or the ids by pointers.
void AnimScript__ConvertVariableReferences(ts_Actor* ts, int thread, int toIds) {
    ts_Thread* t = ts->threads[thread];
    if (!t) return;
    for (unsigned i = 0; i < t->script->varCount; i++) {
        if (toIds) {
            int type = t->varTypes[i];
            if (type == TS_INT) {
                CActor* actor = *(CActor**)&t->vars[i];
                if (Cast__ContainsActor(actor)) {
                    t->varTypes[i] = TS_SAVED_ACTOR;
                    S32 key = actor->saveKey;
                    *(S32*)&t->vars[i] = key;
                    if (lbl_80405840 && lbl_80405840(actor)) {
                        t->varTypes[i] = type;
                        t->vars[i] = 0.0f;
                    }
                } else {
                    int value = Database__GetObjectSaveValue(actor);
                    if (value) {
                        t->varTypes[i] = TS_SAVED_OBJECT;
                        *(S32*)&t->vars[i] = value;
                    }
                }
            }
        } else if (t->varTypes[i] == TS_SAVED_ACTOR) {
            F32* vars = t->vars;
            int key = *(S32*)&vars[i];
            t->varTypes[i] = TS_INT;
            *(CActor**)&vars[i] = CActorMgr__FindBySaveKey(key);
        } else if (t->varTypes[i] == TS_SAVED_OBJECT) {
            F32* vars = t->vars;
            int value = *(S32*)&vars[i];
            t->varTypes[i] = TS_INT;
            *(char**)&vars[i] = Database__FindObjectByLinkedValue(value);
        }
    }
}

// Turns the return addresses on the call stack into offsets from the start of the code.
void AnimScript__MakeStackRelative(int code, ts_Thread* t) {
    S32* stack = t->callStack;
    for (int i = t->callSp; i >= 0; i--) stack[i] -= code;
}

void AnimScript__MakeStackAbsolute(int code, ts_Thread* t) {
    S32* stack = t->callStack;
    for (int i = t->callSp; i >= 0; i--) stack[i] = code + stack[i];
}

// Writes the running threads that are marked as saved. Returns their bit mask.
unsigned AnimScript__SaveState(ts_Actor* ts, SavedThread* out) {
    unsigned mask = 0;
    for (int i = 0; i < TS_THREAD_COUNT; i++) {
        ts_Thread* t = 0;
        if (ts->threads[i] && ts->threads[i]->pc) t = ts->threads[i];
        if (!t) continue;
        memcpy(lbl_803D5C18, t->vars, t->script->varCount * 4);
        AnimScript__ConvertVariableReferences(ts, i, 1);
        if (t->saved) {
            int code = ts->threads[i] ? (int)ts->threads[i]->script->code : 0;
            mask |= 1 << i;
            out->callSp = t->callSp;
            out->sp = t->sp;
            out->stateSize = t->stateSize;
            out->stringSize = t->stringSize;
            if (t->pc) {
                out->pcOffset = (int)t->pc - code;
                out->nextOpcode = *t->pc;
            }
            out->scriptFlags = ts->scriptFlags;
            out->preRestoreEntry = t->preRestoreEntry;
            out->postRestoreEntry = t->postRestoreEntry;
            // The unused parts of the stacks are cleared.
            int k;
            for (k = t->callSp + 1; k < t->script->callDepth; k++) t->callStack[k] = 0;
            for (k = t->sp + 1; k < t->script->stackSize; k++) {
                U8* types = t->stackTypes;
                F32* stack = t->stack;
                types[k] = TS_NONE;
                stack[k] = 0.0f;
            }
            AnimScript__MakeStackRelative(code, t);
            out->label = t->label;
            out->ticksLeft = t->ticksLeft;
            out->condition = t->condition;
            out->flags = t->flags;
            out->source = t->source;
            memcpy(out->state, t->state, t->stateSize);
            AnimScript__MakeStackAbsolute(code, t);
            if (t->stringSize) {
                char* p = (char*)out + (t->stateSize + kSavedThreadHeader);
                for (unsigned v = 0; v < t->script->varCount; v++) {
                    if (t->varTypes[v] == TS_HEAP_STRING) {
                        char* text = *(char**)&t->vars[v];
                        unsigned size = strlen(text) + 1;
                        for (unsigned c = 0; c < size; c++) *p++ = *text++;
                    }
                }
            }
            int extra = t->stringSize + kSavedThreadHeader;
            int size = t->stateSize + extra;
            size += AlignPadding(size);
            out = (SavedThread*)((char*)out + size);
        }
        AnimScript__ConvertVariableReferences(ts, i, 0);
        memcpy(t->vars, lbl_803D5C18, t->script->varCount * 4);
    }
    return mask;
}

void AnimScript__FreeStringVars(ts_Thread* t) {
    if (!t->script->varCount) return;
    for (unsigned i = 0; i < t->script->varCount; i++) {
        if (t->varTypes[i] == TS_HEAP_STRING) MemFree(*(void**)&t->vars[i]);
    }
}

// Allocates the string variables again and fills them from the save data.
void AnimScript__RestoreStringVars(ts_Thread* t, SavedThread* saved) {
    if (t->script->varCount && t->stringSize) {
        char* p = (char*)saved + (t->stateSize + kSavedThreadHeader);
        for (unsigned i = 0; i < t->script->varCount; i++) {
            if (t->varTypes[i] == TS_HEAP_STRING) {
                int size = strlen(p) + 1;
                char* text = (char*)MemAlloc(size, 8);
                strcpy(text, p);
                p += size;
                t->vars[i] = *(F32*)&text;
            }
        }
    }
}

// Reads the threads of the mask that AnimScript__SaveState returned. Returns the number of bytes read.
int AnimScript__RestoreState(ts_Actor* ts, SavedThread* saved, unsigned mask) {
    int total = 0;
    for (int i = 0; i < TS_THREAD_COUNT; i++) {
        ts_Thread* t = ts->threads[i];
        if (t && t->saved && (mask & (1 << i))) {
            int code = (int)t->script->code;
            t->callSp = saved->callSp;
            t->sp = saved->sp;
            t->stateSize = saved->stateSize;
            t->stringSize = saved->stringSize;
            t->preRestoreEntry = saved->preRestoreEntry;
            t->postRestoreEntry = saved->postRestoreEntry;
            if (t->pc) t->pc = (S32*)(code + saved->pcOffset);
            t->ticksLeft = saved->ticksLeft;
            t->condition = saved->condition;
            t->label = saved->label;
            t->flags = saved->flags;
            ts->scriptFlags = saved->scriptFlags;
            AnimScript__FreeStringVars(t);
            memcpy(t->state, saved->state, t->stateSize);
            AnimScript__RestoreStringVars(t, saved);
            AnimScript__MakeStackAbsolute(code, t);
            int extra = t->stringSize + kSavedThreadHeader;
            int size = t->stateSize + extra;
            size = size + AlignPadding(size);
            saved = (SavedThread*)((char*)saved + size);
            total += size;
            AnimScript__ConvertVariableReferences(ts, i, 0);
        }
    }
    return total;
}

void AnimScript__SetPreRestoreEntryPoint(ts_Actor* ts, int thread, int entry) {
    ts_Thread* t = ts->threads[thread];
    if (t) t->preRestoreEntry = entry;
}

void AnimScript__SetPostRestoreEntryPoint(ts_Actor* ts, int thread, int entry) {
    ts_Thread* t = ts->threads[thread];
    if (t) t->postRestoreEntry = entry;
}

// Entry of the script that is called before its state is restored, -1 for none.
int AnimScript__GetPreRestoreEntryPoint(ts_Actor* ts, int thread) {
    ts_Thread* t = ts->threads[thread];
    if (t) return t->preRestoreEntry;
    return -1;
}

int AnimScript__GetPostRestoreEntryPoint(ts_Actor* ts, int thread) {
    ts_Thread* t = ts->threads[thread];
    if (t) return t->postRestoreEntry;
    return -1;
}

}

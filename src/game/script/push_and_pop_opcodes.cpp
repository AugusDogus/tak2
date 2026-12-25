// Script opcodes that push, load, drop and exchange values on the stack of a thread.
#define OWNS_802A73E8
#include "game/functions.h"
#include "game/script.h"

// Scripts compiled with label names have a debug word after every opcode.
static inline void SkipDebugWord(ts_Thread* t, S32** pc) { if (t && t->script->labelText) (*pc)++; }

// Going through a reference keeps the operand order of the original.
template <class T> static inline T& At(T* items, int i) { return items[i]; }

template <class T> static inline void Swap(T* items, int a, int b)
{
    T old = At(items, a);
    At(items, a) = At(items, b);
    At(items, b) = old;
}

extern "C" {

// Pushes the condition of the thread.
int AnimScript__OpPushFlag(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int value = ts->threads[thread]->condition;
    t->PushType(TS_INT);
    t->stack[t->sp] = *(float*)&value;
    return 0;
}

// Pops an integer into the condition of the thread.
int AnimScript__OpPopFlag(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int value = t->PopInt();
    ts->threads[thread]->condition = value;
    return 0;
}

// Replaces the address on the top of the stack by the value stored there.
int AnimScript__OpLoadIndirectInt(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    const F32* address = *(F32**)&t->stack[t->sp];
    t->SetType(TS_INT);
    t->stack[t->sp] = *address;
    return 0;
}

int AnimScript__Op125LoadIndirectInt(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    const F32* address = *(F32**)&t->stack[t->sp];
    t->SetType(TS_INT);
    t->stack[t->sp] = *address;
    return 0;
}

int AnimScript__OpLoadIndirectFloat(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    const F32* address = *(F32**)&t->stack[t->sp];
    t->SetType(TS_FLOAT);
    t->stack[t->sp] = *address;
    return 0;
}

// Pushes the integer that follows in the code.
int AnimScript__OpPushInt(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    S32* code = *pc;
    int value = *code;
    *pc = code + 1;
    t->PushType(TS_INT);
    t->stack[t->sp] = *(float*)&value;
    return 0;
}

int AnimScript__OpPushFloat(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    S32* code = *pc;
    float value = *(F32*)code;
    *pc = code + 1;
    t->PushType(TS_FLOAT);
    t->stack[t->sp] = value;
    return 0;
}

// Pushes a string of the script. Its number follows in the code.
int AnimScript__OpPushString(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    S32* code = *pc;
    int index = *code;
    *pc = code + 1;
    int text = t->script->strings[index];
    t->sp++;
    t->stack[t->sp] = *(float*)&text;
    t->stackTypes[t->sp] = TS_STRING;
    return 0;
}

// Drops the top of the stack, and frees it if it is a temporary string.
int AnimScript__OpDrop(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    if (t->stackTypes[t->sp] == TS_TEMP_STRING) {
        char* text = *(char**)&t->stack[t->sp];
        if (text) delete[] text;
    }
    t->stack[t->sp--] = 0.0f;
    return 0;
}

// Exchanges the top of the stack with the value `depth` slots below it.
int AnimScript__OpSwap(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int depth = t->PopInt();
    Swap(t->stack, t->sp, t->sp - depth);
    Swap(t->stackTypes, t->sp, t->sp - depth);
    return 0;
}

}

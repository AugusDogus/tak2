// The last opcodes of the animation script interpreter: saving variables on the call stack, animation rates, and the parts of the script label.
#define OWNS_802AB084
#include "game/functions.h"
#include "game/script.h"

extern "C" {

F32* Script__GetVariableAddressByIndex(ts_Thread* t, int index);

// Scripts compiled with label text have a debug word after every opcode.
static inline void SkipDebugWord(ts_Thread* t, S32** pc) {
    if (t && t->script->labelText) ++*pc;
}

static inline S32 ReadWord(S32** pc) {
    S32* p = *pc;
    S32 word = *p;
    *pc = p + 1;
    return word;
}

// A rate comes from the stack, or from the code when the thread does not exist.
static inline float PopOrReadFloat(ts_Thread* t, S32** pc) {
    float value;
    if (t) {
        if (t->script->labelText) ++*pc;
        value = t->PopFloat();
    } else {
        F32* p = (F32*)*pc;
        value = *p;
        *pc = (S32*)(p + 1);
    }
    return value;
}

// The operand is the index of the variable. Its type is not saved.
int Script__SaveVariableToStack(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int index = ReadWord(pc);
    S32* var = (S32*)Script__GetVariableAddressByIndex(t, index);
    t->callSp++;
    t->callStack[t->callSp] = *var;
    return 0;
}

int Script__RestoreVariableFromStack(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int index = ReadWord(pc);
    F32* var = Script__GetVariableAddressByIndex(t, index);
    *var = ((F32*)t->callStack)[t->callSp--];
    return 0;
}

int AnimScript__OpSetAnimRate(ts_Actor* ts, int thread, S32** pc) {
    float rate = PopOrReadFloat(ts->threads[thread], pc);
    AnimPlayer__SetRate((char*)&ts->players[0], rate);
    return 0;
}

int AnimScript__OpSetSecondaryAnimRate(ts_Actor* ts, int thread, S32** pc) {
    float rate = PopOrReadFloat(ts->threads[thread], pc);
    AnimPlayer__SetRate((char*)&ts->players[1], rate);
    return 0;
}

// Sets the sub-action: the low byte of the label.
int AnimScript__OpSetLabelLow(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int value = t->PopInt();
    ts_Thread* target = ts->threads[thread];
    target->label = ((U16)target->label & 0xFF00) + (value & 0xFF);
    return 0;
}

// Pushes the sub-action.
int AnimScript__OpPushLabelLow(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int value = (U8)ts->threads[thread]->label;
    t->Push(*(float*)&value, TS_INT);
    return 0;
}

// Sets the entry: the high byte of the label. The value must already be shifted.
int AnimScript__OpSetLabelHigh(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int value = t->PopInt();
    ts_Thread* target = ts->threads[thread];
    target->label = (U8)target->label + (value & ~0xFF);
    return 0;
}

// Pushes the entry, not shifted down.
int AnimScript__OpPushLabelHigh(ts_Actor* ts, int thread, S32** pc) {
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int value = ts->threads[thread]->label & 0xFF00;
    t->Push(*(float*)&value, TS_INT);
    return 0;
}

// Opcodes 137, 138, 139 and 36: no effect.
int AnimScript__OpNop137() { return 0; }
int AnimScript__OpNop138() { return 0; }
int AnimScript__OpNop139() { return 0; }
int AnimScript__OpNop36() { return 0; }

}

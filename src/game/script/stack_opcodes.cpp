// Opcodes of the animation scripts that work on the stack: variables, arithmetic, logic, compares, jumps and calls.
#define OWNS_802A8A9C
#include "game/functions.h"
#include "game/script.h"

// Scripts compiled with label text have one debug word after every opcode.
static inline void SkipDebugWord(ts_Thread* t, S32** pc)
{
    if (t && t->script->labelText) (*pc)++;
}

// Converts a slot that holds an integer.
static inline void ToFloat(F32* slot) { *slot = (float)*(S32*)slot; }

static inline void JumpTo(ts_Actor* ts, int thread, S32** pc, int offset) { *pc = (S32*)ts->CodeAddress(thread, offset); }
static inline void PushReturn(ts_Thread* t, S32** pc)
{
    t->callSp++;
    t->callStack[t->callSp] = (S32)PORT_ADDR(*pc);
}

extern "C" {

// Pops n and pushes a copy of the slot n places below the new top.
int AnimScript__OpPick(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int depth = t->PopInt();
    t->stack[t->sp + 1] = t->stack[t->sp - depth];
    t->stackTypes[t->sp + 1] = t->stackTypes[t->sp - depth];
    t->sp++;
    return 0;
}

int AnimScript__OpPushVariable(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int index = *(*pc)++;
    F32* value = Script__GetVariableAddressByIndex(t, index);
    t->sp++;
    t->stack[t->sp] = *value;
    t->stackTypes[t->sp] = t->varTypes[index];
    return 0;
}

// Pops the top slot into a variable. A heap string that another variable holds already is copied, so that each has its own.
int AnimScript__OpPopVariable(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int index = *(*pc)++;
    Script__PrepareVariableForPop(t, index);
    t->vars[index] = t->PopFloat();
    if (t->varTypes[index] == TS_HEAP_STRING) {
        for (unsigned i = 0; i < t->script->varCount; i++) {
            if (i != index && t->varTypes[i] == TS_HEAP_STRING && *(S32*)&t->vars[i] == *(S32*)&t->vars[index]) {
                char* text = PORT_PTR(char, *(S32*)&t->vars[i]);
                char* copy = (char*)MemAlloc(strlen(text) + 1, 8);
                strcpy(copy, text);
                int address = (int)PORT_ADDR(copy);
                t->vars[index] = *(float*)&address;
                break;
            }
        }
    }
    return 0;
}

// Arithmetic: two integers give an integer, everything else a float.
int AnimScript__OpAdd(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int typeB = t->stackTypes[t->sp];
    int typeA = t->stackTypes[t->sp - 1];
    F32* b = t->Pop();
    F32* a = t->Top();
    if (typeB == typeA && typeB == TS_INT) {
        *(S32*)a = *(S32*)a + *(S32*)b;
        t->SetType(TS_INT);
    } else {
        if (typeB != typeA) {
            if (typeB == TS_INT) ToFloat(b);
            else ToFloat(a);
        }
        *a = *a + *b;
        t->SetType(TS_FLOAT);
    }
    return 0;
}

int AnimScript__OpSubtract(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int typeB = t->stackTypes[t->sp];
    int typeA = t->stackTypes[t->sp - 1];
    F32* b = t->Pop();
    F32* a = t->Top();
    if (typeB == typeA && typeB == TS_INT) {
        *(S32*)a = *(S32*)a - *(S32*)b;
        t->SetType(TS_INT);
    } else {
        if (typeB != typeA) {
            if (typeB == TS_INT) ToFloat(b);
            else ToFloat(a);
        }
        *a = *a - *b;
        t->SetType(TS_FLOAT);
    }
    return 0;
}

int AnimScript__OpMultiply(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int typeB = t->stackTypes[t->sp];
    int typeA = t->stackTypes[t->sp - 1];
    F32* b = t->Pop();
    F32* a = t->Top();
    if (typeB == typeA && typeB == TS_INT) {
        *(S32*)a = *(S32*)a * *(S32*)b;
        t->SetType(TS_INT);
    } else {
        if (typeB != typeA) {
            if (typeB == TS_INT) ToFloat(b);
            else ToFloat(a);
        }
        *a = *a * *b;
        t->SetType(TS_FLOAT);
    }
    return 0;
}

int AnimScript__OpDivide(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int typeB = t->stackTypes[t->sp];
    int typeA = t->stackTypes[t->sp - 1];
    F32* b = t->Pop();
    F32* a = t->Top();
    if (typeB == typeA && typeB == TS_INT) {
        *(S32*)a = *(S32*)a / *(S32*)b;
        t->SetType(TS_INT);
    } else {
        if (typeB != typeA) {
            if (typeB == TS_INT) ToFloat(b);
            else ToFloat(a);
        }
        *a = *a / *b;
        t->SetType(TS_FLOAT);
    }
    return 0;
}

int AnimScript__OpModulo(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int b = *(S32*)t->Pop();
    *(S32*)t->Top() = *(S32*)t->Top() % b;
    t->SetType(TS_INT);
    return 0;
}

// Operations on the bits of integers.
int AnimScript__OpBitAnd(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int b = *(S32*)t->Pop();
    int bits = *(S32*)t->Top() & b;
    t->stack[t->sp] = *(float*)&bits;
    return 0;
}

int AnimScript__OpBitOr(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int b = *(S32*)t->Pop();
    int bits = *(S32*)t->Top() | b;
    t->stack[t->sp] = *(float*)&bits;
    return 0;
}

int AnimScript__OpBitXor(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int b = *(S32*)t->Pop();
    int bits = *(S32*)t->Top() ^ b;
    t->stack[t->sp] = *(float*)&bits;
    return 0;
}

int AnimScript__OpBitNot(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int bits = ~*(S32*)t->Top();
    t->stack[t->sp] = *(float*)&bits;
    return 0;
}

// Logical operations: any number other than 0 is true.
int AnimScript__OpLogicalAnd(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int typeB = t->stackTypes[t->sp];
    int typeA = t->stackTypes[t->sp - 1];
    F32* b = &t->stack[t->sp];
    F32* a = &t->stack[t->sp - 1];
    if (typeB == TS_INT) ToFloat(b);
    if (typeA == TS_INT) *a = (float)*(S32*)&t->stack[t->sp - 1];
    t->sp--;
    if (*b != 0.0f && *a != 0.0f) *(S32*)&t->stack[t->sp] = 1;
    else *(S32*)&t->stack[t->sp] = 0;
    t->SetType(TS_INT);
    return 0;
}

int AnimScript__OpLogicalOr(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int typeB = t->stackTypes[t->sp];
    int typeA = t->stackTypes[t->sp - 1];
    F32* b = &t->stack[t->sp];
    F32* a = &t->stack[t->sp - 1];
    if (typeB == TS_INT) ToFloat(b);
    if (typeA == TS_INT) *a = (float)*(S32*)&t->stack[t->sp - 1];
    t->sp--;
    if (*b != 0.0f || *a != 0.0f) *(S32*)&t->stack[t->sp] = 1;
    else *(S32*)&t->stack[t->sp] = 0;
    t->SetType(TS_INT);
    return 0;
}

int AnimScript__OpLogicalNot(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    F32* value = t->Top();
    if (t->stackTypes[t->sp] == TS_INT) ToFloat(value);
    if (*value == 0.0f) *(S32*)&t->stack[t->sp] = 1;
    else *(S32*)&t->stack[t->sp] = 0;
    t->SetType(TS_INT);
    return 0;
}

// Converts the top slot to an integer.
int AnimScript__OpToInt(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    if (t->stackTypes[t->sp] != TS_INT) {
        int value = (int)t->stack[t->sp];
        t->stack[t->sp] = *(float*)&value;
        t->SetType(TS_INT);
    }
    return 0;
}

// Converts the top slot to a float.
int AnimScript__OpToFloat(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    if (t->stackTypes[t->sp] != TS_FLOAT) {
        ToFloat(t->Top());
        t->SetType(TS_FLOAT);
    }
    return 0;
}

// Replaces two numbers a, b by -1 (a < b), 0 (equal) or 1 (a > b), which the conditional jumps and calls below test.
int AnimScript__OpCompareStack(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int typeB = t->stackTypes[t->sp];
    F32* b = t->Pop();
    int typeA = t->stackTypes[t->sp];
    F32* a = t->Pop();
    int order;
    if (typeB == TS_INT && typeA == TS_INT) {
        int x = *(S32*)a;
        int y = *(S32*)b;
        if (x >= y) {
            order = 0;
            if (x > y) order = 1;
        } else {
            order = -1;
        }
    } else {
        if (typeB == TS_INT) ToFloat(b);
        if (typeA == TS_INT) ToFloat(a);
        if (*a < *b) {
            order = -1;
        } else {
            order = 0;
            if (*a > *b) order = 1;
        }
    }
    t->Push(*(float*)&order, TS_INT);
    return 0;
}

// Conditional jumps: pop the target, an offset in the code, and the result of a compare.
int AnimScript__OpJumpIfStackNotEqual(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order != 0) JumpTo(ts, thread, pc, target);
    return 0;
}

int AnimScript__OpJumpIfStackEqual(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order == 0) JumpTo(ts, thread, pc, target);
    return 0;
}

int AnimScript__OpJumpIfStackLess(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order == -1) JumpTo(ts, thread, pc, target);
    return 0;
}

int AnimScript__OpJumpIfStackGreater(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order == 1) JumpTo(ts, thread, pc, target);
    return 0;
}

int AnimScript__OpJumpIfStackLessEqual(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order != 1) JumpTo(ts, thread, pc, target);
    return 0;
}

int AnimScript__OpJumpIfStackGreaterEqual(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order != -1) JumpTo(ts, thread, pc, target);
    return 0;
}

// Conditional calls, with the same operands as the jumps.
int AnimScript__OpCallIfNotEqual(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order != 0) {
        PushReturn(t, pc);
        JumpTo(ts, thread, pc, target);
    }
    return 0;
}

int AnimScript__OpCallIfEqual(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order == 0) {
        PushReturn(t, pc);
        JumpTo(ts, thread, pc, target);
    }
    return 0;
}

int AnimScript__OpCallIfLess(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order == -1) {
        PushReturn(t, pc);
        JumpTo(ts, thread, pc, target);
    }
    return 0;
}

int AnimScript__OpCallIfGreater(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order == 1) {
        PushReturn(t, pc);
        JumpTo(ts, thread, pc, target);
    }
    return 0;
}

int AnimScript__OpCallIfLessEqual(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order != 1) {
        PushReturn(t, pc);
        JumpTo(ts, thread, pc, target);
    }
    return 0;
}

int AnimScript__OpCallIfGreaterEqual(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    int order = t->PopInt();
    if (order != -1) {
        PushReturn(t, pc);
        JumpTo(ts, thread, pc, target);
    }
    return 0;
}

// Calls the native function with the import number that follows; one that was not found is skipped.
int AnimScript__OpCallNative(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    S32* operand = *pc;
    int index = *operand;
    *pc = operand + 1;
    ts_NativeFn native = (ts_NativeFn)t->natives[index];
    if (native) native(ts, thread, t->nativeArgs[index]);
    return 0;
}

int AnimScript__OpCall(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    int target = t->PopInt();
    PushReturn(t, pc);
    *pc = (S32*)((S32)PORT_ADDR(t->script->code) + target);
    return 0;
}

int AnimScript__OpReturn(ts_Actor* ts, int thread, S32** pc)
{
    ts_Thread* t = ts->threads[thread];
    SkipDebugWord(t, pc);
    *pc = PORT_PTR(S32, t->callStack[t->callSp--]);
    return 0;
}

}

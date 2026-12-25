// Access to a script thread from C++: its value stack, its variables by name or index, and the table of native functions.
#define OWNS_802AB084
#include "game/functions.h"
#include "game/script.h"

extern "C" {

unsigned HashString(const char* text, unsigned length, unsigned seed) asm("Hash__Buffer32");

void Script__PrepareVariableForPop(ts_Thread* t, int index);

// A type tag that is copied as a struct.
struct TypeTag {
    U8 type;
};

static inline void PushVariable(ts_Thread* t, int index) {
    t->sp++;
    t->stack[t->sp] = t->vars[index];
    U8 type = t->varTypes[index];
    t->stackTypes[t->sp] = type;
}

// The address of a variable.
F32* Script__GetVariableAddressByIndex(ts_Thread* t, int index) { return t->vars + index; }

// The index of a variable, -1 if the script has none of that name.
int ts_FindVar(ts_Thread* t, const char* name) {
    int hash = HashString(name, strlen(name), 0);
    ts_Script* script = t->script;
    for (U32 i = 0; i < script->varCount; i++) {
        if (hash == script->vars[i].nameHash) return i;
    }
    return -1;
}

// The ts_Type of the top slot.
U8 ScriptTopType(ts_Actor* ts, int thread) {
    ts_Thread* t = ts->threads[thread];
    return t->stackTypes[t->sp];
}

void ts_PushInt(ts_Actor* ts, int thread, int value) {
    ts_Thread* t = ts->threads[thread];
    t->PushType(TS_INT);
    ((S32*)t->stack)[t->sp] = value;
}

void ts_PushFloat(ts_Actor* ts, int thread, float value) {
    ts_Thread* t = ts->threads[thread];
    t->PushType(TS_FLOAT);
    t->stack[t->sp] = value;
}

// temporary: whoever pops the string frees it. heap: the variable that receives it owns it.
void ScriptPushPointer(ts_Actor* ts, int thread, const char* text, int temporary, int heap) {
    ts_Thread* t = ts->threads[thread];
    if (temporary) t->PushType(TS_TEMP_STRING);
    else if (heap) t->PushType(TS_HEAP_STRING);
    else t->PushType(TS_STRING);
    t->stack[t->sp] = *(float*)&text;
}

// Converts a float. Any other type is returned as it is, so this also pops pointers.
int ts_PopInt(ts_Actor* ts, int thread) {
    ts_Thread* t = ts->threads[thread];
    float value = t->stack[t->sp];
    int result;
    if (t->stackTypes[t->sp] == TS_FLOAT) result = (int)value;
    else result = *(S32*)&value;
    t->sp--;
    return result;
}

float ts_PopFloat(ts_Actor* ts, int thread) {
    ts_Thread* t = ts->threads[thread];
    float value = t->stack[t->sp];
    if (t->stackTypes[t->sp] == TS_INT) value = (float)*(int*)&value;
    t->sp--;
    return value;
}

// *owned is set when the caller has to free the string.
char* ts_PopString(ts_Actor* ts, int thread, int* owned) {
    ts_Thread* t = ts->threads[thread];
    *owned = t->stackTypes[t->sp] == TS_TEMP_STRING;
    return (char*)t->PopInt();
}

// A name that the script does not have leaves the value on the stack.
void Script__PopToVariable(ts_Actor* ts, int thread, const char* name) {
    ts_Thread* t = ts->threads[thread];
    int index = ts_FindVar(t, name);
    if (index != -1) {
        Script__PrepareVariableForPop(t, index);
        t->vars[index] = t->PopFloat();
    }
}

void Script__PopToVariableByIndex(ts_Actor* ts, int thread, int index) {
    ts_Thread* t = ts->threads[thread];
    Script__PrepareVariableForPop(t, index);
    t->vars[index] = t->PopFloat();
}

// A name that the script does not have pushes nothing.
void Script__PushVariable(ts_Actor* ts, int thread, const char* name) {
    ts_Thread* t = ts->threads[thread];
    int index = ts_FindVar(t, name);
    if (index != -1) PushVariable(t, index);
}

void Script__PushVariableByIndex(ts_Actor* ts, int thread, int index) {
    ts_Thread* t = ts->threads[thread];
    PushVariable(t, index);
}

void ts_SetVarInt(ts_Actor* ts, int thread, const char* name, int value) {
    ts_PushInt(ts, thread, value);
    Script__PopToVariable(ts, thread, name);
}

void ts_SetVarFloat(ts_Actor* ts, int thread, const char* name, float value) {
    ts_PushFloat(ts, thread, value);
    Script__PopToVariable(ts, thread, name);
}

// Stores a copy of the text, which the variable owns.
void Script__SetStringVariable(ts_Actor* ts, int thread, const char* name, const char* text) {
    char* copy = (char*)MemAlloc(strlen(text) + 1, 8);
    strcpy(copy, text);
    ScriptPushPointer(ts, thread, copy, 0, 1);
    Script__PopToVariable(ts, thread, name);
}

void ts_SetVarIntByIndex(ts_Actor* ts, int thread, int index, int value) {
    ts_PushInt(ts, thread, value);
    Script__PopToVariableByIndex(ts, thread, index);
}

void ts_SetVarFloatByIndex(ts_Actor* ts, int thread, int index, float value) {
    ts_PushFloat(ts, thread, value);
    Script__PopToVariableByIndex(ts, thread, index);
}

// The getters by name do not test the name: if it is unknown they pop whatever is on top of the stack.
int ts_GetVarInt(ts_Actor* ts, int thread, const char* name) {
    Script__PushVariable(ts, thread, name);
    return ts_PopInt(ts, thread);
}

float ScriptGetVariableFloat(ts_Actor* ts, int thread, const char* name) {
    Script__PushVariable(ts, thread, name);
    return ts_PopFloat(ts, thread);
}

char* ScriptGetVariableString(ts_Actor* ts, int thread, const char* name, int* owned) {
    Script__PushVariable(ts, thread, name);
    return ts_PopString(ts, thread, owned);
}

int ts_GetVarIntByIndex(ts_Actor* ts, int thread, int index) {
    Script__PushVariableByIndex(ts, thread, index);
    return ts_PopInt(ts, thread);
}

float ts_GetVarFloatByIndex(ts_Actor* ts, int thread, int index) {
    Script__PushVariableByIndex(ts, thread, index);
    return ts_PopFloat(ts, thread);
}

int ts_GetVarIndex(ts_Actor* ts, int thread, const char* name) { return ts_FindVar(ts->threads[thread], name); }

// The name must exist: there is no test for -1.
F32* Script__GetVariableAddress(ts_Actor* ts, int thread, const char* name) {
    ts_Thread* t = ts->threads[thread];
    int index = ts_FindVar(t, name);
    return t->vars + index;
}

// Registering a function again only replaces its argument. A name that is taken by another function returns 0.
// A new entry returns what its slot held before, normally 0 too.
int ts_RegisterNative(void* fn, const char* name, int arg) {
    U32 hash = HashString(name, strlen(name), 0);
    // Written out: a for loop compiles to another first test.
    int i = 0;
    if (gNativeTable.count > 0) {
        do {
            if (gNativeTable.entries[i].nameHash == hash) {
                if (gNativeTable.entries[i].fn == (S32)fn) {
                    gNativeTable.entries[i].fn = (S32)fn;
                    gNativeTable.entries[i].arg = arg;
                    return gNativeTable.entries[i].fn;
                }
                return 0;
            }
            i++;
        } while (i < gNativeTable.count);
    }
    gNativeTable.entries[gNativeTable.count].nameHash = hash;
    gNativeTable.entries[gNativeTable.count].arg = arg;
    int previous = gNativeTable.entries[gNativeTable.count].fn;
    gNativeTable.entries[gNativeTable.count].fn = (S32)fn;
    gNativeTable.count++;
    return previous;
}

// Prepares a variable for the value on top of the stack: frees the heap string it owns, unless that string is the new value,
// and converts between int and float. A variable that holds a string takes the type of the value.
void Script__PrepareVariableForPop(ts_Thread* t, int index) {
    if (t->varTypes[index] == TS_HEAP_STRING) {
        int release = 1;
        int text = *(S32*)&t->vars[index];
        if (t->stackTypes[t->sp] == TS_HEAP_STRING && *(S32*)&t->stack[t->sp] == text) release = 0;
        if (release) {
            MemFree((void*)text);
            t->vars[index] = 0.0f;
        }
    }
    TypeTag top = ((TypeTag*)t->stackTypes)[t->sp];
    int varType = t->varTypes[index];
    if (varType != top.type) {
        switch (varType) {
        case TS_INT:
            if (top.type == TS_FLOAT) {
                int value = (int)t->stack[t->sp];
                t->stack[t->sp] = *(float*)&value;
                t->stackTypes[t->sp] = varType;
            }
            break;
        case TS_FLOAT:
            if (top.type == TS_INT) {
                F32* slot = &t->stack[t->sp];
                *slot = (float)*(S32*)slot;
                t->stackTypes[t->sp] = varType;
            }
            break;
        case TS_STRING:
            ((TypeTag*)t->varTypes)[index] = top;
            break;
        case TS_HEAP_STRING:
            ((TypeTag*)t->varTypes)[index] = top;
            break;
        }
    }
}

}

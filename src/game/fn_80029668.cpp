#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, int*);
void Heap_DeleteArray(void*);

int sprintf(char*, const char*, ...);     // sprintf
char* fn_801D5A28(const char*);               // find object by name
float ScriptGetVariableFloat(void*, int, const char*);   // get script variable (float)
void ts_SetVarFloat(void*, int, const char*, float);
void ts_SetVarInt(void*, int, const char*, int);
}

// Script (name, n): if none of the switches name1..name<n> has finished (curOnTime is -1 or
// still positive), reset them all (curOnTime = onTime = -1, locked on) and push 1; else push 0.
extern "C" void Planetarium__AreMultSwitchesActive(char* a, void* b) {
    int ok = 1;
    int own;
    char* name = ts_PopString(a, b, &own);
    int n = ts_PopInt(a, b);
    char buf[0x20];
    int i;
    i = 1;
    if (ok <= n) do {
        sprintf(buf, "%s%d", name, i);
        float t = ScriptGetVariableFloat(F(void*, fn_801D5A28(buf), 0x80), 3, "curOnTime");
        if (t != -1.0f && !(t > 0.0f)) {
            ok = 0;
            break;
        }
    } while (++i <= n);
    if (ok) {
        for (i = 1; i <= n; i++) {
            sprintf(buf, "%s%d", name, i);
            char* o = fn_801D5A28(buf);
            ts_SetVarFloat(F(void*, o, 0x80), 3, "curOnTime", -1.0f);
            ts_SetVarFloat(F(void*, o, 0x80), 3, "onTime", -1.0f);
            ts_SetVarInt(F(void*, o, 0x80), 3, "bIsLockedOn", 1);
        }
    }
    if (own && name) delete[] name;
    ts_PushInt(a, b, ok);
}

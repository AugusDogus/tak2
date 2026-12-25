#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;            // game globals (+0x38c0 = debug message log)
extern char gEvents[];           // message dispatcher
extern char lbl_803465D8[], lbl_803465B8[];   // debug formats
int ts_PopInt(void*, void*);
int ScriptTopType(void*, void*);        // type of the next script argument
char* ts_PopString(void*, void*, S32*);
void DebugPrintf(const char*, ...);   // debug printf
char* ts_PopActor(void*, void*, int);  // script object argument
void CEventDispatcher_SendTo(void*, int, int, void*, void*);
}

// Script: send message arg0 from the caller to the object in the last argument, with an optional
// int or string argument.
extern "C" void TriggerEventDataToActor(char* a, void* b) {
    int msg = ts_PopInt(a, b);
    int data = 0;
    int own = 0;
    switch (ScriptTopType(a, b)) {
    case 1:
    case 2:
        data = ts_PopInt(a, b);
        break;
    case 3:
    case 4:
    case 5:
        data = (int)ts_PopString(a, b, &own);
        break;
    }
    char* to = ts_PopActor(a, b, 0);
    if (F(int, gWorld, 0x38c0)) {
        char* actor = F(char*, to, 0x80);
        DebugPrintf(lbl_803465D8, a + 0xd0, a, msg, msg & 0xffff, actor + 0xd0, actor);
        DebugPrintf(lbl_803465B8, data);
    }
    CEventDispatcher_SendTo(gEvents, msg, data, F(void*, a, 0xc8), to);
    if (own && data) delete[] (char*)data;
}

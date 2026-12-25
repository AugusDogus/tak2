#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;            // game globals (+0x38c0 = debug message log)
extern char gEvents[];           // message dispatcher
extern char lbl_80346588[], lbl_803465B8[];   // debug formats
int ts_PopInt(void*, void*);
int ScriptTopType(void*, void*);        // type of the next script argument
char* ts_PopString(void*, void*, S32*);
void DebugPrintf(const char*, ...);   // debug printf
void CEventDispatcher_Send(void*, int, int, void*, void*);
}

// Script: post message arg0 from the caller with an optional int or string argument.
extern "C" void TriggerEventData(char* a, void* b) {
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
    if (F(int, gWorld, 0x38c0)) {
        DebugPrintf(lbl_80346588, a + 0xd0, a, msg, msg & 0xffff);
        DebugPrintf(lbl_803465B8, data);
    }
    CEventDispatcher_Send(gEvents, msg, data, F(void*, a, 0xc8), 0);
    if (own && data) delete[] (char*)data;
}

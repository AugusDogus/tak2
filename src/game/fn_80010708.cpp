#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char gEvents[];           // message dispatcher
int ts_PopInt(void*, void*);
int ScriptTopType(void*, void*);        // type of the next script argument
char* ts_PopString(void*, void*, S32*);
void fn_801CA8D4(void*, int, int, void*);
}

// Script: post message arg0 from the caller (no debug log) with an optional int or string argument.
extern "C" void TriggerEventToAll(char* a, void* b) {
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
    fn_801CA8D4(gEvents, msg, data, F(void*, a, 0xc8));
    if (own && data) delete[] (char*)data;
}

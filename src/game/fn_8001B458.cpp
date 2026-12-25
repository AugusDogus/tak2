#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
extern char gEvents[];             // message dispatcher
void CEventDispatcher_SendTo(void*, int, void*, void*, void*);
}

struct Group { S32 n; GP(GP(char)) items; };

// Script (msg, group): send msg to every object in the group.
extern "C" void TriggerBox__TriggerInstances(char* a, void* b) {
    int msg = ts_PopInt(a, b);
    Group* g = PORT_PTR(Group, ts_PopInt(a, b));
    for (int i = 0; i < g->n; i++) {
        if (g->items[i]) CEventDispatcher_SendTo(gEvents, msg, 0, 0, g->items[i]);
    }
}

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
extern S32 lbl_80404E00;                // live group entries
}

struct Group { S32 n; GP(GP(char)) items; };

// Script (group): free a group made by TriggerBox__CacheInstances.
extern "C" void TriggerBox__DestroyInstances(char* a, void* b) {
    Group* g = (Group*)ts_PopInt(a, b);
    if (g) {
        if (g->items) delete[] g->items;
        lbl_80404E00 -= 1 + g->n;
        delete g;
    }
}

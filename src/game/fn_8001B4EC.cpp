#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument

}

struct Group { S32 n; GP(GP(char)) items; };

// Script (group, object): remove the object from the group (clears its slots).
extern "C" void TriggerBox__PurgeInstances(char* a, void* b) {
    Group* g = (Group*)ts_PopInt(a, b);
    char* o = ts_PopActor(a, b, 0);
    if (g) {
        for (int i = 0; i < g->n; i++) {
            if (g->items[i] == o) g->items[i] = 0;
        }
    }
}

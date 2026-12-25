#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
char* ts_PopString(void*, void*, S32*);
int PickupIdFromName(void*, const char*);
}

// Script (object, name, unused int): PickupIdFromName(object +0x5bf8, name). The name is not freed,
// as in the original.
extern "C" void Avatar__GetInventoryIdFromPickupName(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int own;
    char* name = ts_PopString(a, b, &own);
    ts_PopInt(a, b);
    ts_PushInt(a, b, PickupIdFromName(F(void*, o, 0x5bf8), name));
}

#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument

}

// Script (object, v): 1 if the object's +0x5bf8 component is in state v.
extern "C" void Avatar__CheckForInventoryHandItem(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int v = ts_PopInt(a, b);
    if (F(int, F(char*, o, 0x5bf8), 0x1b0) == v) ts_PushInt(a, b, 1);
    else ts_PushInt(a, b, 0);
}

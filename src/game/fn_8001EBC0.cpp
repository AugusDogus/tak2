#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new

}
struct Obj {
    char pad[0x14];
    virtual ~Obj();
};

// Script (object): delete the object.
extern "C" void DinkyGames__DestroySplitScreenBorder(char* a, void* b) {
    Obj* o = (Obj*)ts_PopInt(a, b);
    if (o) delete o;
}

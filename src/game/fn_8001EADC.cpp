#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new

void* fn_800F3078(void*);   // ctor
}
struct Track {
    char pad[0x14];
    virtual void v0();
    virtual void Start();   // +0x10
};

// Script: push a new started 0x18-byte track (fn_800F3078).
extern "C" void DinkyGames__ShowSplitScreenBorder(char* a, void* b) {
    Track* t = (Track*)fn_800F3078(Heap_New(0x18));
    t->Start();
    ts_PushInt(a, b, (int)t);
}

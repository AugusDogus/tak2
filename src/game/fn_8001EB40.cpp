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
struct Track {
    char pad[0x14];
    virtual void v0();
    virtual void Start();   // +0x10
};

// Script (track): start it.
extern "C" void DinkyGames__UpdateSplitScreenBorder(char* a, void* b) {
    Track* t = (Track*)ts_PopInt(a, b);
    if (t) t->Start();
}

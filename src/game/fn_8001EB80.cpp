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
    virtual void v1();
    virtual void Stop();    // +0x18
};

// Script (track): stop it.
extern "C" void DinkyGames__HideSplitScreenBorder(char* a, void* b) {
    Track* t = (Track*)ts_PopInt(a, b);
    if (t) t->Stop();
}

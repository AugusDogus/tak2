#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
extern char gEvents[];             // message dispatcher
void fn_8010F108(void*, int);
int CAvatar_StartAnimation(void*, int, int, int, int, int);
void CEventDispatcher_Send(void*, int, void*, void*, void*);
}

// Script (object): fn_8010F108(object, 0), CAvatar_StartAnimation(object, 0x3600, 1, 1, 0, 1), broadcast
// message 0xa0096 and set object +0x210 = 3.
extern "C" void TriggerBox__WaterDeath__Triggered(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    fn_8010F108(o, 0);
    CAvatar_StartAnimation(o, 0x3600, 1, 1, 0, 1);
    CEventDispatcher_Send(gEvents, 0xa0096, 0, a, 0);
    F(int, o, 0x210) = 3;
}

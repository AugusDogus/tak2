#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
extern GP(char) gActorMgr;
extern S32 lbl_803A150C[];   // player colours
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void* Heap_New(int);                 // new
int sprintf(char*, const char*, ...);     // sprintf

int strcasecmp(const char*, const char*);   // strcmp
}

// Script (object, name): 1 if the object's model name equals name.
extern "C" void DinkyGames__IsTriggerBoxName(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int own = 1;
    char* name = ts_PopString(a, b, &own);
    ts_PushInt(a, b, strcasecmp(name, F(char*, F(char*, o, 0x80), 0x94) + 0x20) == 0);
}

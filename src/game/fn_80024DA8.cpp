#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void* Heap_New(int);
void Heap_DeleteArray(void*);
extern GP(char) gSurfaces;
extern char lbl_80345F34[];
int CSurfaceTable_FindType(void*, const char*, int);

extern TypeId kClass_Enemy[];
}

// Script (object): push (is type kClass_Enemy, field +0x858), or (0, -1) without an object.
extern "C" void Enemy__IsActorEnemy(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    if (o) {
        ts_PushInt(a, b, (F(unsigned, o, 0) & kClass_Enemy[0].mask) == kClass_Enemy[0].value);
        ts_PushInt(a, b, F(int, o, 0x858));
    } else {
        ts_PushInt(a, b, 0);
        ts_PushInt(a, b, -1);
    }
}

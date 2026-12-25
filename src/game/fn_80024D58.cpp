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

void fn_800B64AC(char*, int);
}

// Script (object, value): fn_800B64AC(object, value).
extern "C" void Enemy__AddToGroup(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    fn_800B64AC(o, ts_PopInt(a, b));
}

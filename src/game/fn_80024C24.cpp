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

extern F32 lbl_803471A0[];
void Enemy_SetStateByName(char*, char*, int, char*, float);
}
struct ArgInfo { char pad[8]; signed char next; char pad2[0x2b]; GP(unsigned char) types; };

struct Ctx { char pad[0xf0]; GP(ArgInfo) args[4]; };

// Script (object, name, value): set a named property; the value is popped as int, float or
// string according to the script's next argument type (1/2/3).
extern "C" void Enemy__SetState(char* a, void* b) {
    char* s = 0;
    char* o = ts_PopActor(a, b, 0);
    int iv = 0;
    int own1;
    char* name = ts_PopString(a, b, &own1);
    int own2 = 0;
    ArgInfo* ai = ((Ctx*)a)->args[(int)b];
    float fv = lbl_803471A0[0];
    switch (ai->types[ai->next]) {
    case 1: iv = ts_PopInt(a, b); break;
    case 2: fv = ts_PopFloat(a, b); break;
    case 3: s = ts_PopString(a, b, &own2); break;
    default: return;
    }
    Enemy_SetStateByName(o, name, iv, s, fv);
    if (own1 && name) delete[] name;
    if (own2 && s) delete[] s;
}

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopString(void*, void*, S32*);
char* ts_PopActor(void*, void*, int);   // script object argument
int ActorTypeIdFromName(const char*);           // type id by name, -1 if none
char* fn_8002F040(S32*, int, void*, void*, int);   // best target of the listed types
void ts_PushInt(void*, void*, int);
}

// Script (type name, object): best target of that type for the caller relative to the object
// (flag 0).
extern "C" void GetNearestEnvActorByNameNoConditions(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    char* o = ts_PopActor(a, b, 0);
    char* self = F(char*, a, 0xc8);
    int type = ActorTypeIdFromName(name);
    char* r = fn_8002F040(&type, 1, self, o, 0);
    if (own && name) delete[] name;
    ts_PushInt(a, b, (int)r);
}

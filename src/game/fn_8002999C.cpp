#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void Heap_DeleteArray(void*);

void fn_8020B5C8(void*, int);
void fn_80252418(void*);
void fn_802523D0(void*);
}
struct Obj {
    char pad[0x30];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual void SetHidden(int);   // +0x60
};

// Script (object, hide): hide or show the object.
extern "C" void Simple__HidePtr(char* a, void* b) {
    int h = 1;
    char* o = ts_PopActor(a, b, 0);
    if (ts_PopInt(a, b) == 0) h = 0;
    ((Obj*)o)->SetHidden(h);
    fn_8020B5C8(o, h);
    if (h) fn_80252418(o);
    else fn_802523D0(o);
}

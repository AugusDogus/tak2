#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void fn_801BBA44(void*);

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
extern "C" void fn_8002999C(char* a, void* b) {
    int h = 1;
    char* o = fn_801D5FBC(a, b, 0);
    if (fn_802AB650(a, b) == 0) h = 0;
    ((Obj*)o)->SetHidden(h);
    fn_8020B5C8(o, h);
    if (h) fn_80252418(o);
    else fn_802523D0(o);
}

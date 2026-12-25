#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument

}

struct Obj {
    char pad[0x30];
    virtual void Show_pad0();
    virtual void Show_pad1();
    virtual void Show_pad2();
    virtual void Show_pad3();
    virtual void Show_pad4();
    virtual void Show_pad5();
    virtual void Show_pad6();
    virtual void Show_pad7();
    virtual void Show_pad8();
    virtual void Show_pad9();
    virtual void Show_pad10();
    virtual void Show(int);
};

// Script (object, v): object->Show(v == 1).
extern "C" void Avatar__Hide(char* a, void* b) {
    Obj* o = (Obj*)ts_PopActor(a, b, 0);
    if (ts_PopInt(a, b) == 1) o->Show(1);
    else o->Show(0);
}

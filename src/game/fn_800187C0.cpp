#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument

}

struct Field {
    char pad[0x14];
    virtual void Eval_pad0();
    virtual void Eval_pad1();
    virtual void Eval_pad2();
    virtual float Eval(Vec3f*);
};

// Script (object, field): the field's value at the object's position.
extern "C" void Avatar__GetProximityToPath(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    Field* f = (Field*)ts_PopInt(a, b);
    Vec3f p = F(Vec3f, o, 0x34);
    ts_PushFloat(a, b, f->Eval(&p));
}

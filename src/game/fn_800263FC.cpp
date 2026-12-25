#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

}
struct Obj {
    char pad[0x30];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16();
    virtual void Sync();       // +0x90
    virtual void v18(); virtual void v19();
    virtual void Moved();      // +0xa8
};

// Script (object, x, y, z): teleport the object.
extern "C" void Simple__SetPosition(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    Vec3f* p = &F(Vec3f, o, 0x34);
    p->x = ts_PopFloat(a, b);
    p->y = ts_PopFloat(a, b);
    p->z = ts_PopFloat(a, b);
    ((Obj*)o)->Moved();
    ((Obj*)o)->Sync();
}

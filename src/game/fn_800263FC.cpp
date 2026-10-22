#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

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
extern "C" void fn_800263FC(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    Vec3f* p = &F(Vec3f, o, 0x34);
    p->x = fn_802AB6B8(a, b);
    p->y = fn_802AB6B8(a, b);
    p->z = fn_802AB6B8(a, b);
    ((Obj*)o)->Moved();
    ((Obj*)o)->Sync();
}

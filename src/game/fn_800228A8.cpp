#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern char lbl_80346EA0[];   // "PPAppear"
extern F32 lbl_80346EAC[];
void* ParticleEmitter_Create(const char* name, Vec3f* pos, void*, int, int, int, int, int, int);  // spawn
void CSimple_UpdateCollisionMask(void*);
void fn_8020B5C8(void*, int);
void fn_80252418(void*);
}
struct Obj {
    char pad[0x30];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual void SetHidden(int);   // +0x60
};

// Script (object): make the object vanish.
extern "C" void DinkyDart__DisablePlate(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(int, o, 0x520) = 0;
    CSimple_UpdateCollisionMask(o);
    ((Obj*)o)->SetHidden(1);
    fn_8020B5C8(o, 1);
    fn_80252418(o);
}

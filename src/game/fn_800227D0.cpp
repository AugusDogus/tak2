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
void fn_802523D0(void*);
}
struct Obj {
    char pad[0x30];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual void SetHidden(int);   // +0x60
};

// Script (object): make the object appear.
extern "C" void DinkyDart__EnablePlate(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    Vec3f p;
    Vec3f s;
    Vec3f* pp = &p;
    Vec3f* op = &F(Vec3f, o, 0x34);
    Vec3f* ps = &s;
    pp->x = op->x; pp->y = op->y; pp->z = op->z;
    { float z = lbl_80346EAC[0]; ps->z = z; ps->y = z; ps->x = z; }
    ParticleEmitter_Create(lbl_80346EA0, pp, ps, 0, 0, 0, 1, 0, -1);
    F(int, o, 0x520) = 1;
    CSimple_UpdateCollisionMask(o);
    ((Obj*)o)->SetHidden(0);
    fn_8020B5C8(o, 0);
    fn_802523D0(o);
}

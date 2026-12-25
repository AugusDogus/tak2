#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

extern char lbl_80346EA0[];   // "PPAppear"
extern F32 lbl_80346EAC[];
void* fn_80293088(const char* name, Vec3f* pos, void*, int, int, int, int, int, int);  // spawn
void fn_8020B34C(void*);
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
extern "C" void fn_800227D0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    Vec3f p;
    Vec3f s;
    Vec3f* pp = &p;
    Vec3f* op = &F(Vec3f, o, 0x34);
    Vec3f* ps = &s;
    pp->x = op->x; pp->y = op->y; pp->z = op->z;
    { float z = lbl_80346EAC[0]; ps->z = z; ps->y = z; ps->x = z; }
    fn_80293088(lbl_80346EA0, pp, ps, 0, 0, 0, 1, 0, -1);
    F(int, o, 0x520) = 1;
    fn_8020B34C(o);
    ((Obj*)o)->SetHidden(0);
    fn_8020B5C8(o, 0);
    fn_802523D0(o);
}

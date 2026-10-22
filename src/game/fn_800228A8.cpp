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
extern "C" void fn_800228A8(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(int, o, 0x520) = 0;
    fn_8020B34C(o);
    ((Obj*)o)->SetHidden(1);
    fn_8020B5C8(o, 1);
    fn_80252418(o);
}

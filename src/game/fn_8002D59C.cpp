#include "port/types.h"
#include "math/vec.h"
struct Obj {
    char pad0[0x34];
    Vec3f pos;                          // +0x34
    char pad40[0x3c4 - 0x40];
    Vec3f grab;                         // +0x3c4
    void SetGrab(const Vec3f& v) { grab = v; }
};
struct Ctx { char pad0[0xc8]; GP(Obj) self; };
extern "C" {
Obj* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
int fn_8023B958(void*, const char*, unsigned char*);
void fn_800B59C8(Obj*, Vec3f*);        // object grab point
void fn_80208F18(Obj*, Obj*, int, float);
}

// Script (object, node): attach the object to the caller's named node, keeping its offset from
// the grab point (+0x3c4).
extern "C" void fn_8002D59C(Ctx* a, void* b) {
    Obj* o = fn_801D5FBC(a, b, 0);
    Obj* self = a->self;
    S32 own;
    char* name = fn_802AB73C(a, b, &own);
    unsigned char idx;
    fn_8023B958(self, name, &idx);
    Vec3f t;
    fn_800B59C8(o, &t);
    o->SetGrab(o->pos - t);
    fn_80208F18(o, self, idx, 1.0f);
    if (own && name) delete[] name;
}
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=0 PPC_RET=fn_802AB73C=0x92600000
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0x92600000 PPC_SEEDSTUB=1

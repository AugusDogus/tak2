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
Obj* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
int CActor_GetBoneMatrix(void*, const char*, unsigned char*);
void fn_800B59C8(Obj*, Vec3f*);        // object grab point
void fn_80208F18(Obj*, Obj*, int, float);
}

// Script (object, node): attach the object to the caller's named node, keeping its offset from
// the grab point (+0x3c4).
extern "C" void Eagle__DirectionalAttachActor(Ctx* a, void* b) {
    Obj* o = ts_PopActor(a, b, 0);
    Obj* self = a->self;
    S32 own;
    char* name = ts_PopString(a, b, &own);
    unsigned char idx;
    CActor_GetBoneMatrix(self, name, &idx);
    Vec3f t;
    fn_800B59C8(o, &t);
    o->SetGrab(o->pos - t);
    fn_80208F18(o, self, idx, 1.0f);
    if (own && name) delete[] name;
}

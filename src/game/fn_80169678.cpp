#include "port/types.h"
struct Obj {
    char pad[0x30];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual void v11(int);
};
struct A { GP(Obj) o; };
extern "C" {
int CAvatar_StartAnimation(Obj* o, int a, int b, int c, int d, int e);
void fn_8010F108(Obj* o, int a);
extern const F32 lbl_803655B0[];
void fn_80169678(A* self) {
    self->o->v11(0);
    CAvatar_StartAnimation(self->o, 0x3700, 1, 1, 0, 1);
    *(F32*)((char*)self->o + 0x224) = lbl_803655B0[0];
    fn_8010F108(self->o, 1);
}
}

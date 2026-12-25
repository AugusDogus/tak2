#include "port/types.h"
// Updated object (vptr +0x2c).
struct Obj {
    char pad[0x13];
    signed char layer;                  // +0x13
    char pad14[8];
    GP(struct Obj) next;                   // +0x1c
    char pad20[0xc];
    virtual void s0();
    virtual void s1();
    virtual void Update(float);   // +0x18
};
extern "C" Obj* lbl_80405920;            // object list
extern "C" signed char lbl_80405924;     // lowest layer to update
// Update the objects on layers >= the current one.
extern "C" void UiAnimator__UpdateAll(float dt)
{
    for (Obj* o = lbl_80405920; o; o = o->next)
        if (o->layer >= lbl_80405924) o->Update(dt);
}

#include "port/types.h"
extern "C" {
extern char lbl_803823A8[], lbl_80382368[], lbl_80382AC8[];
void fn_80265AF8(void* o, int flags);
}
struct Mixin {
    S32 f0;
    GP(char) vt;
    ~Mixin() { vt = lbl_80382AC8; }
};
struct Base {
    char pad[0x28];
    GP(char) vt;
};
struct O : Base {
    Mixin m;
};
// Destructor: restores the tables of the class (+0x28) and of its mix-in (+0x2c), destroys the mix-in and runs the
// base destructor.
extern "C" void fn_8026B6E8(O* o, int flags)
{
    o->m.vt = lbl_80382368;
    o->vt = lbl_803823A8;
    o->m.~Mixin();
    fn_80265AF8(o, flags);
}

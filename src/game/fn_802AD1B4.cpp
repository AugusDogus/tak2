#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xd0]; S32 v0d0; };
extern "C" {
void fn_802AD1F0(O* o);
void Bone__UpdateTransform(int p);
}
extern "C" void fn_802AD1B4(O* o)
{
    if (o) {
        fn_802AD1F0(o);
        Bone__UpdateTransform(o->v0d0);
    }
}

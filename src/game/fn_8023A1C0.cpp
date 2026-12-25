#include "port/types.h"
extern "C" { extern char lbl_803813D0[]; void DynamicBoneChain__Destroy(void* o, int flags); }
struct Ch { char d[0x34]; virtual void Free(int flags); };   // vptr at +0x34, slot 0
// Destructor: restores the table, releases the sibling (+0x17c) when there is no child, runs the base destructor.
extern "C" void BoneChain__Destroy(char* o, int flags)
{
    PORT_F(char*, o, 0x34) = lbl_803813D0;
    if (!PORT_F(S32, o, 0)) {
        Ch* s = PORT_F(Ch*, o, 0x17c);
        if (s) s->Free(3);
    }
    DynamicBoneChain__Destroy(o, flags);
}

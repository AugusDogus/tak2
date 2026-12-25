#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int Bone__IsRenderable(void* p);
void fn_8023ED30(void* o);
void BoneChain__ApplyRootTransform(void* o);
}
// When the member's handle (+0xc / +0x34) is live, runs the two update steps.
extern "C" void fn_8023ECE4(char* o)
{
    if (Bone__IsRenderable(PORT_F(char*, PORT_F(char*, o, 0xc), 0x34))) {
        fn_8023ED30(o);
        BoneChain__ApplyRootTransform(o);
    }
}

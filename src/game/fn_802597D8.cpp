#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_8024C648(void* o, int a, int b);
// Applies the argument to the object and its chain (+0x38).
extern "C" void DynamicBoneChain__CollideAllWithBoxes(char* o, int a)
{
    fn_8024C648(o, a, 0);
    char* c = PORT_F(char*, o, 0x38);
    if (c) DynamicBoneChain__CollideAllWithBoxes(c, a);
}

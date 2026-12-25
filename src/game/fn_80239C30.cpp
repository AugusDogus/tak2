#include "port/types.h"
extern "C" void BoneChainSet__OnBoneUpdated(void* o, int a, int b);
// Forwards the last two arguments.
extern "C" void fn_80239C30(char* o, int x, int a, int b)
{
    BoneChainSet__OnBoneUpdated(o, a, b);
}

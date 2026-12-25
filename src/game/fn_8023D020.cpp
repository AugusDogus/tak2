#include "port/types.h"
extern "C" {
void BoneChainSet__SetUpdateMode(void* p, int a);
void SecondaryModelSet__SetUpdateMode(void* p, int a);
}
// Applies the argument to the owner (+0xa0) and the controller (+0xa4) when present.
extern "C" void fn_8023D020(char* o, int a)
{
    char* p = PORT_F(char*, o, 0xa0);
    if (p) BoneChainSet__SetUpdateMode(p, a);
    char* c = PORT_F(char*, o, 0xa4);
    if (c) SecondaryModelSet__SetUpdateMode(c, a);
}

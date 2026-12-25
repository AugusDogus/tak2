#include "port/types.h"
extern "C" {
void BoneChainSet__ResetAll(void* p);
void fn_80280490(void* p);
}
// Updates the owner (+0xa0) and the controller (+0xa4) when present.
extern "C" int fn_8023D070(char* o)
{
    char* p = PORT_F(char*, o, 0xa0);
    if (p) BoneChainSet__ResetAll(p);
    char* c = PORT_F(char*, o, 0xa4);
    if (c) fn_80280490(c);
}

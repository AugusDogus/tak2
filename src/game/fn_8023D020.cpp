#include "port/types.h"
extern "C" {
void fn_80239E04(void* p, int a);
void fn_802805D0(void* p, int a);
}
// Applies the argument to the owner (+0xa0) and the controller (+0xa4) when present.
extern "C" void fn_8023D020(char* o, int a)
{
    char* p = PORT_F(char*, o, 0xa0);
    if (p) fn_80239E04(p, a);
    char* c = PORT_F(char*, o, 0xa4);
    if (c) fn_802805D0(c, a);
}

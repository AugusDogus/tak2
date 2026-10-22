#include "port/types.h"
extern "C" {
void fn_80274C38(void* p, int z);
void fn_801BAC74(void* p);
void fn_801BB9E0(void* p);    // operator delete
}
// Release: the owner at +0xc if there is one (fn_80274C38), else the buffer at +0x14. Deleting form when flags & 1.
extern "C" void fn_801CA940(char* o, int flags)
{
    if (PORT_F(void*, o, 0xc)) fn_80274C38(PORT_F(void*, o, 0xc), 0);
    else if (PORT_F(void*, o, 0x14)) fn_801BAC74(PORT_F(void*, o, 0x14));
    if (flags & 1) fn_801BB9E0(o);
}

#include "port/types.h"
extern "C" {
int fn_80235DD4(void* p);
void fn_801BB9E0(void* p);   // operator delete
}
// Destructor: releases each of the entries (0x30 bytes from +4) and frees the object when bit 0 of the flags is set.
extern "C" void fn_80235F7C(char* o, int flags)
{
    for (int i = 0; i < PORT_F(S32, o, 0x604); i++) fn_80235DD4(o + 4 + i * 0x30);
    if (flags & 1) delete o;
}

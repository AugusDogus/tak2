#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802621B4(void* a, void* b);
void fn_801BB9E0(void* p);   // operator delete
}
// Destructor: releases the record and frees the object when bit 0 of the flags is set.
extern "C" void fn_8026298C(char* o, int flags)
{
    char* p = PORT_F(char*, o, 0x14);
    char* b = PORT_F(char*, o, 0x1c);
    fn_802621B4(PORT_F(char*, PORT_F(char*, p, 0), 0), b);
    if (flags & 1) delete o;
}

#include "port/types.h"
extern "C" {
extern char lbl_8037B8F8[];   // vtable
void fn_801CE640(void* o);
void fn_801CECC4(void* o, int flags);
void fn_801BB9E0(void* p);    // operator delete
}
// Destructor (deleting form when flags & 1).
extern "C" void fn_801CE5E8(char* o, int flags)
{
    PORT_F(void*, o, 0x10) = lbl_8037B8F8;
    fn_801CE640(o);
    fn_801CECC4(o + 8, 2);
    if (flags & 1) fn_801BB9E0(o);
}

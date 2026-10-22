#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382318[];
void fn_80265080(void* o);
}
// Destructor: base cleanup, table pointers and free when bit 0 of the flags is set.
extern "C" void fn_80264D64(char* o, int flags)
{
    fn_80265080(o);
    PORT_F(char*, o, 0x2c) = lbl_80382318;
    PORT_F(char*, o, 0x18) = lbl_80382318;
    if (flags & 1) delete o;
}

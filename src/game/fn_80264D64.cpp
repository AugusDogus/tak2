#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382318[];
void AmbientMixer__StopVoices(void* o);
}
// Destructor: base cleanup, table pointers and free when bit 0 of the flags is set.
extern "C" void fn_80264D64(char* o, int flags)
{
    AmbientMixer__StopVoices(o);
    PORT_F(char*, o, 0x2c) = lbl_80382318;
    PORT_F(char*, o, 0x18) = lbl_80382318;
    if (flags & 1) delete o;
}

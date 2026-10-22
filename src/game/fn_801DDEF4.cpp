#include "port/types.h"
extern "C" {
int fn_801FA078(char* t);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to the state fn_801FA078 reports for the owner's target (+0x584).
extern "C" void fn_801DDEF4(char* o, int ch)
{
    int r = fn_801FA078(PORT_F(char*, PORT_F(char*, o, 0xc8), 0x584));
    fn_802AB564(o, ch, r);
}

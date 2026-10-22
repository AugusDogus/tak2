#include "port/types.h"
extern "C" {
char* fn_802AB650(void* o, int ch);
void fn_802AB564(void* o, int ch, char* v);
}
// Sets the channel to the address 4 bytes into the object the channel points to.
extern "C" void fn_801E0948(char* o, int ch)
{
    fn_802AB564(o, ch, fn_802AB650(o, ch) + 4);
}

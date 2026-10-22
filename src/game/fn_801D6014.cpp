#include "port/types.h"
extern "C" void fn_802AB564(void* o, int ch, int v);
// Sets channel ch to the default value at +0xc8.
extern "C" void fn_801D6014(char* o, int ch)
{
    fn_802AB564(o, ch, PORT_F(S32, o, 0xc8));
}

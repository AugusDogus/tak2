#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_80405778;
void fn_80254B64(int g, void* o);
}
// Registers the object with the global (once).
extern "C" void fn_80252418(char* o)
{
    if (PORT_F(S32, o, 0x18c) != 1) {
        fn_80254B64(lbl_80405778, o);
        PORT_F(S32, o, 0x18c) = 1;
    }
}

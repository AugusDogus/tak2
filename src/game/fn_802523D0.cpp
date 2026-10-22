#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_80405778;
void fn_80254690(int g, void* o);
}
// Unregisters the object from the global (once).
extern "C" void fn_802523D0(char* o)
{
    if (PORT_F(S32, o, 0x18c)) {
        fn_80254690(lbl_80405778, o);
        PORT_F(S32, o, 0x18c) = 0;
    }
}

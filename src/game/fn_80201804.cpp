#include "port/types.h"
extern "C" {
void fn_80209BA4(void* o);
void fn_802ADA04(int v);
}
// Unless in state 3, refreshes and notifies with the value at +0xc of the object at +0x80.
extern "C" void fn_80201804(char* o)
{
    if (PORT_F(S32, o, 0x630) != 3) {
        fn_80209BA4(o);
        fn_802ADA04(PORT_F(S32, PORT_F(char*, o, 0x80), 0xc));
    }
}

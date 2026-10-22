#include "port/types.h"
extern "C" {
extern char lbl_8037B8F8[];   // vtable
void fn_801CEC80(void* p);
}
// Constructor: vptr at +0x10, sub-object at +8, empty list. Returns this.
extern "C" void* fn_801CE59C(char* o)
{
    PORT_F(void*, o, 0x10) = lbl_8037B8F8;
    fn_801CEC80(o + 8);
    PORT_F(S32, o, 4) = 0;
    PORT_F(S32, o, 0) = 0;
    return o;
}

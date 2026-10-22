#include "port/types.h"
extern "C" {
extern char lbl_80381418[];
void fn_8023E714(void* o);
}
// Constructor: base init, table pointer and cleared fields.
extern "C" char* fn_80248CD0(char* o)
{
    fn_8023E714(o);
    int z = 0;
    PORT_F(char*, o, 0x34) = lbl_80381418;
    PORT_F(S32, o, 0x38) = z;
    PORT_F(S32, o, 0x3c) = z;
    PORT_F(S32, o, 0x54) = z;
    return o;
}

#include "port/types.h"
extern "C" {
extern F32 lbl_8038022C[];
extern char lbl_803813D0[];
void fn_80248CD0(void* o);
}
// Constructor: base init, table pointer, no sibling and the default value (+0x180).
extern "C" char* fn_8023A170(char* o)
{
    fn_80248CD0(o);
    float k = lbl_8038022C[0];
    PORT_F(char*, o, 0x34) = lbl_803813D0;
    PORT_F(S32, o, 0x17c) = 0;
    PORT_F(F32, o, 0x180) = k;
    return o;
}

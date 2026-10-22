#include "port/types.h"
extern "C" {
extern const F32 lbl_8037B08C[];
extern char lbl_8037B858[];
}
// Constructor: id, float constant, two zeroed words, vptr at +0x18. Returns this.
extern "C" void* fn_801C9E10(void* o, int id)
{
    PORT_F(S32, o, 8) = 0;
    PORT_F(char*, o, 0x18) = lbl_8037B858;
    PORT_F(S32, o, 0) = id;
    PORT_F(F32, o, 4) = lbl_8037B08C[0];
    PORT_F(S32, o, 0xc) = 0;
    return o;
}

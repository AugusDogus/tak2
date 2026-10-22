#include "port/types.h"
extern "C" void fn_8022BB40(void* o);
// Prepares the object; when the child (+0x34) has entries clears the two fields of the record and returns 1.
extern "C" int fn_8022E6E0(char* o, char* r)
{
    if (PORT_F(S32, o, 0x20) & 1) {} else fn_8022BB40(o);
    char* c = PORT_F(char*, o, 0x34);
    int n;
    if (c) n = PORT_F(S32, c, 0x18);
    else n = 0;
    if (n > 0) {
        PORT_F(S32, r, 0x54) = 0;
        PORT_F(S32, r, 0) = 0;
        return 1;
    }
    return 0;
}

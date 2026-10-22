#include "port/types.h"
extern "C" void fn_801C99B4(char* o, char* a, char* b, char* c, char* d, char* e, float);
// Forwards with the three sub-objects at +0xc, +0x18 and +0x24.
extern "C" void fn_801C9980(char* o, char* d, char* e, float pf1)
{
    fn_801C99B4(o, o + 0xc, o + 0x18, o + 0x24, d, e, pf1);
}

#include "port/types.h"
extern "C" char* strncpy(char* d, const char* s, int n);   // strncpy
// Copies the name (up to 0x20) into +0x1d8 and terminates it.
extern "C" void fn_802020A8(char* o, const char* s)
{
    strncpy(o + 0x1d8, s, 0x20);
    PORT_F(char, o, 0x1f7) = 0;
}

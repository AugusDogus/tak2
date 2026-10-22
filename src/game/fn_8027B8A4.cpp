#include "port/types.h"
#include "game/vtab.h"
extern "C" char* fn_80191044(char* d, const char* s, int n);   // strncpy
// Copies the name (+0x38 of the object at +4) into the second object's buffer (+0x20 of the block at +0x94).
extern "C" void fn_8027B8A4(char* a, char* b)
{
    fn_80191044(PORT_F(char*, b, 0x94) + 0x20, PORT_F(char*, a, 4) + 0x38, 0x20);
}

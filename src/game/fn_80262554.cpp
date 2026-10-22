#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_80312B9C(void* h, int v);
// Disables the handle (+8 of the record at +0x1c); returns 1.
extern "C" int fn_80262554(char* o)
{
    char* h = PORT_F(char*, PORT_F(char*, o, 0x1c), 8);
    if (h) fn_80312B9C(h, 0);
    return 1;
}

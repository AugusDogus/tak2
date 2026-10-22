#include "port/types.h"
#include "game/vtab.h"
// Clears two fields of the record at +0x14.
extern "C" void fn_80263D68(char* o)
{
    char* p = PORT_F(char*, o, 0x14);
    int z = 0;
    PORT_F(S32, p, 0x1d0) = z;
    PORT_F(S32, p, 0x1c0) = z;
}

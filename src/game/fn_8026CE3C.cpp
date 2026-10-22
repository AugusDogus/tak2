#include "port/types.h"
#include "game/vtab.h"
// The float at +0x18 of record i (0x1c bytes each) of the table at +0x24.
extern "C" float fn_8026CE3C(char* o, int i)
{
    return PORT_F(F32, PORT_F(char*, o, 0x24) + i * 0x1c, 0x18);
}

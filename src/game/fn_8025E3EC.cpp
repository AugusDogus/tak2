#include "port/types.h"
#include "game/vtab.h"
// Returns the word at +0xc of record i (16 bytes each) of the table at +0x14 of the object at +8.
extern "C" int fn_8025E3EC(char* o, int i)
{
    char* t = PORT_F(char*, PORT_F(char*, o, 8), 0x14);
    return PORT_F(S32, t + i * 16, 0xc);
}

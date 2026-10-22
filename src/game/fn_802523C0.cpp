#include "port/types.h"
#include "game/vtab.h"
// Returns the address of entry i (0xc bytes) of the table at +0x168.
extern "C" char* fn_802523C0(char* o, int i)
{
    return PORT_F(char*, o, 0x168) + i * 0xc;
}

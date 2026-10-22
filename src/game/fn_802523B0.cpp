#include "port/types.h"
#include "game/vtab.h"
// Returns entry i of the word table at +0x164.
extern "C" int fn_802523B0(char* o, int i)
{
    return PORT_F(S32*, o, 0x164)[i];
}

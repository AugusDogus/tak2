#include "port/types.h"
#include "game/vtab.h"
struct Sb { S32 d; virtual int Go(int v); };   // vptr at +4, slot 0
// Calls the virtual of the object at +0x14 with the entry i of the word table at +0x24.
extern "C" int fn_80256CD0(char* o, int i)
{
    return PORT_F(Sb*, o, 0x14)->Go(PORT_F(S32*, o, 0x24)[i]);
}

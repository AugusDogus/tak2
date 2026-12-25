#include "port/types.h"
#include "game/vtab.h"
// Entry id (low 16 bits) of the table at +4; 0 for the invalid id 0xffff.
extern "C" int AnimationTable__GetById(char* o, int id)
{
    if (id == 0xffff) return 0;
    return PORT_F(S32*, o, 4)[id & 0xffff];
}

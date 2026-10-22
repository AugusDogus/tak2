#include "port/types.h"
struct TexSet { char pad[0x2c]; GP(U16) ids; };
// Texture id of entry i of the set.
extern "C" unsigned short fn_802B7F44(TexSet* s, int i)
{
    return s->ids[i];
}

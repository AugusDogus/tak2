#include "port/types.h"
struct Chunk { U16 type, flags; S32 size; U16 x8; char name[0x36]; };
// The chunk's name when it has one (flag 2), else 0.
extern "C" char* Database__GetObjectName(Chunk* c)
{
    if ((c->flags & 2) && c->name[0]) return c->name;
    return 0;
}

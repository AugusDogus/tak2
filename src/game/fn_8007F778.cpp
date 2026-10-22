#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3i { S32 x, y, z; };
// Move the attached sound emitter to the object's position.
extern "C" void fn_8007F778(char* o)
{
    char* s = F(char*, o, 0x420);
    if (s) F(V3i, s, 0x10) = F(V3i, o, 0x34);
}

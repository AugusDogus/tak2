#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Track { char pad[0x70]; F32 v; char rest[0x2c]; };
// Set field 0x70 of the three tracks (last to first).
extern "C" void fn_800711D0(char* o, float v)
{
    Track* t = F(Track*, o, 0x30);
    for (int i = 2; i >= 0; i--) t[i].v = v;
}

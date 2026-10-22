#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Track { char pad[0x4]; S32 v; char rest[0x98]; };
// Set field 0x4 of the three tracks (last to first).
extern "C" void fn_800711AC(char* o, int v)
{
    Track* t = F(Track*, o, 0x30);
    for (int i = 2; i >= 0; i--) t[i].v = v;
    F(int, o, 0x4) = v;
}

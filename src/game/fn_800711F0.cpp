#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Track { char pad[0x64]; S32 v; char rest[0x38]; };
// Set field 0x64 of the three tracks (last to first).
extern "C" void fn_800711F0(char* o, int v)
{
    Track* t = F(Track*, o, 0x30);
    for (int i = 2; i >= 0; i--) t[i].v = v;
}

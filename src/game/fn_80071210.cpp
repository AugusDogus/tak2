#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Blk { S32 d[8]; };
struct Track { char pad[0x74]; Blk b; char rest[0xa0 - 0x74 - 0x20]; };
// Copy one 0x20-byte block into all three tracks.
extern "C" void SaveGame__CopySharedDataToRecords(char* o, Blk* src)
{
    Track* t = F(Track*, o, 0x30);
    for (int i = 0; i <= 2; i++) t[i].b = *src;
}

#include "port/types.h"
#include "game/vtab.h"
extern "C" void* memset(void* p, int c, unsigned n);
// Initialises the two 8-byte headers of the record and links them.
extern "C" void SfxEnvPlayer__InitSourceLists(int unused, char* p)
{
    memset(p, 0, 8);
    char* q = p + 8;
    memset(q, 0, 8);
    int z = 0;
    PORT_F(char*, p, 0x14) = q;
    PORT_F(S32, p, 0x18) = z;
    PORT_F(char*, p, 0x10) = p;
}

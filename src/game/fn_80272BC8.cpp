#include "port/types.h"
#include "game/vtab.h"
extern "C" int MemFree(void* p);
// Releases the block (+0x2c) of an unlocked entry; returns the release result (1 when nothing to do).
extern "C" int Database__FreeObjectData(char* p)
{
    if (p && PORT_F(unsigned char, p, 0) != 0x11 && PORT_F(S32, p, 0x2c) && !(PORT_F(U16, p, 2) & 1)) {
        int r = MemFree(PORT_F(char*, p, 0x2c));
        PORT_F(S32, p, 0x2c) = 0;
        return r;
    }
    return 1;
}

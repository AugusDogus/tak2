#include "port/types.h"
#include "game/vtab.h"
struct Ch { char d[0xc]; VS2(a) virtual void Free(int flags); };   // vptr at +0xc, slot 2
// Copies the value (+0x10) of the object to +0x70 and releases it.
extern "C" void SoundDriver__RestoreAramMark(char* o, Ch* p)
{
    PORT_F(S32, o, 0x70) = PORT_F(S32, (char*)p, 0x10);
    if (p) p->Free(3);
}

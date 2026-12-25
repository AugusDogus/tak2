#include "port/types.h"
#include "game/vtab.h"
struct Ch { char d[0x24]; VS1(a) virtual void Free(int flags); };   // vptr at +0x24, slot 1
// Releases the object when present.
extern "C" void SoundDriver__ReleaseLevelScope(int unused, Ch* p)
{
    if (p) p->Free(3);
}

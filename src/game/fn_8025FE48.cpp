#include "port/types.h"
#include "game/vtab.h"
struct Ch { char d[0xc]; VS2(a) virtual void Free(int flags); };   // vptr at +0xc, slot 2
// Releases the object when present.
extern "C" void SoundDriver__DestroyAramMark(int unused, Ch* p)
{
    if (p) p->Free(3);
}

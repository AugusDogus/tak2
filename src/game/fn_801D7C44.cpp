#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
int Particle__KillOwned(int h, int z);
}
// Releases the handle held in the channel.
extern "C" void Actor__KillOwnedParticle(void* o, int ch)
{
    int h = ts_PopInt(o, ch);
    if (h) Particle__KillOwned(h, 0);
}

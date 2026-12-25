#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
int ParticleEmitter_Kill(int h);
}
// Stops the object whose handle is held in the channel.
extern "C" void Actor__KillParticleEmitter(void* o, int ch)
{
    int h = ts_PopInt(o, ch);
    if (h) ParticleEmitter_Kill(h);
}

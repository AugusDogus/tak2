#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
int Emitter__Activate(int h);
int Emitter__Deactivate(int h);
}
// Applies Emitter__Activate (flag set) or Emitter__Deactivate to the handle in the channel.
extern "C" void Actor__ActivateParticleEmitter(char* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    int h = ts_PopInt(o, ch);
    if (h) {
        if (flag) Emitter__Activate(h);
        else Emitter__Deactivate(h);
    }
}

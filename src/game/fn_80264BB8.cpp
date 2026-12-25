#include "port/types.h"
struct O { char pad[0x24]; GP(void) g; S32 state; };
extern "C" {
void* fn_80269408(void*, O*);
void* SoundGroup__NextVoiceForPlayer(void*, O*, void*);
int fn_802685A8(void*);
int fn_8026849C(void*);
}
extern "C" void SfxPlayer__Update(O* o)
{
    if (o->state != 1) return;
    int all = 1;
    void* n = fn_80269408(o->g, o);
    if (n) do {
        if (!fn_802685A8(n) && !fn_8026849C(n)) all = 0;
        n = SoundGroup__NextVoiceForPlayer(o->g, o, n);
    } while (n && all);
    if (all) o->state = 2;
}

#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void AnimScript__RunActorThread(char* o);
}
extern "C" struct Blk* ts_PopActor(void* o, int ch, int stop);
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS6(f) virtual void Slot46(); };
// Marks the entry's data block and runs its slot 46.
extern "C" void Simple__AIScriptRun(void* o, int ch)
{
    Blk* e = ts_PopActor(o, ch, 0);
    AnimScript__RunActorThread(PORT_F(char*, (char*)e, 0x80));
    e->Slot46();
}

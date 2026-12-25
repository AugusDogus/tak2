#include "port/types.h"
#include "game/vtab.h"
extern "C" void ts_PushInt(void* o, int ch, int v);
struct Tgt { char d[0xc]; VS8(a) VS2(b) virtual int Query(); };   // slot 10
// Sets the channel to the result of slot 10 of the owner's target (+0xa8).
extern "C" void Voice__IsPlaying(char* o, int ch)
{
    Tgt* t = PORT_F(Tgt*, PORT_F(char*, o, 0xc8), 0xa8);
    ts_PushInt(o, ch, t->Query());
}
